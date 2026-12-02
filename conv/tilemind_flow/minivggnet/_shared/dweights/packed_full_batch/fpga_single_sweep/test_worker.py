#!/usr/bin/env python3
"""Offline task-loop tests: no UART, USB, JTAG, reset or board access."""
import importlib.util
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('gather_worker',HERE/'worker.py')
w=importlib.util.module_from_spec(spec);spec.loader.exec_module(w)

class FakeBoard:
    calls=[];results=[];attempt_count=0
    def __init__(self,out,inventory):self.current_tag=None;self.epoch=0
    def initialize(self):pass
    def step(self,*args):return ''
    def call(self,args,*rest):type(self).calls.append(args)
    def stage(self,task,d):
        for name in ('study.bin','study.bin.gz','package.tar.gz','payload.bin'):(d/name).write_bytes(b'test')
        return d/'study.bin','/fake/study'
    def attempt(self,task,binary,remote,d,force_program):
        cls=type(self);kind=cls.results[cls.attempt_count];cls.attempt_count+=1
        return {'result':kind,'records':[['0','0','123',str(task['row']['outputs']),'0']] if kind=='PASS' else [],'programmed_pl':False}

class WorkerTests(unittest.TestCase):
    def run_worker(self,kinds,resume=False):
        with tempfile.TemporaryDirectory(prefix='gather_worker_') as tmp:
            root=Path(tmp);(root/'results/pluto_unroll_flow/conv/fpga/logs').mkdir(parents=True)
            ready=root/'ready.json';ready.write_text(json.dumps({'bitstream_inventory':{}}))
            out=root/'board';out.mkdir()
            tasks=[{'task_id':i,'binary_sha256':'test','image_key':str(i),
                    'row':{'layer':'conv1_1','bitstream':'L4_V512','lmul':1,'rows':2,'strips':1,'outputs':864,'implementation':'packed_full_batch','repeat':1}}
                   for i in range(len(kinds))]
            FakeBoard.calls=[];FakeBoard.results=list(kinds);FakeBoard.attempt_count=0
            if resume:
                d=out/'g0000';d.mkdir();w.save(d/'FINAL.json',dict(tasks[0],result='PASS',attempts=[{'records':[['0','0','100','864','0']],'programmed_pl':True}]))
                FakeBoard.results=list(kinds[1:])
            with patch.object(w,'ROOT',root),patch.object(w,'selection',return_value=tasks),patch.object(w.fc,'Board',FakeBoard),patch.object(sys,'argv',['worker','--execute','--ready',str(ready),'--out-dir',str(out)]):
                w.main()
            return json.loads((out/'RESULTS.json').read_text()),FakeBoard.attempt_count,len(FakeBoard.calls)
    def test_binary_staging_needs_no_network(self):
        board=object.__new__(w.MatchedBoard)
        cache=w.HERE/'binary_cache'
        remote,digest=next(iter(json.loads((cache/'index.json').read_text())['remote_paths'].items()))
        with tempfile.TemporaryDirectory() as tmp:
            dest=Path(tmp)/'image.gz';log=Path(tmp)/'fetch.log'
            with patch.object(w.OriginalBoard,'call',side_effect=AssertionError('Network must not be used')):
                board.call(['rsync','-az','coroni:'+remote,dest],log)
            self.assertEqual(w.sha(dest),digest)
            self.assertIn('LOCAL_CACHE',log.read_text())
    def test_full_batch_panel_evidence(self):
        board=object.__new__(w.MatchedBoard)
        with tempfile.TemporaryDirectory() as tmp:
            d=Path(tmp);(d/'result.txt').write_text('PROFILE pack=10 gemm=20 combine=3 panels=1\n')
            with patch.object(w.OriginalBoard,'attempt',return_value={'result':'PASS'}):
                result=board.attempt(None,None,None,d,force_program=False)
            self.assertEqual(result['full_batch_profile']['panels'],1)
            (d/'result.txt').write_text('PROFILE pack=10 gemm=20 combine=3 panels=2\n')
            with patch.object(w.OriginalBoard,'attempt',return_value={'result':'PASS'}),self.assertRaises(AssertionError):
                board.attempt(None,None,None,d,force_program=False)
    def test_shared_poll_duration(self):
        board=object.__new__(w.MatchedBoard)
        with patch.object(w.OriginalBoard,'step',return_value='POLL_DONE') as method:
            board.step('sh /mnt/sd/k4_app_poll.sh 8; echo reset',100)
            self.assertEqual(method.call_args.args,('sh /mnt/sd/k4_app_poll.sh 60; echo reset',100))
            board.step('md5sum image',90)
            self.assertEqual(method.call_args.args,('md5sum image',90))
    def test_success(self):
        result,attempts,calls=self.run_worker(['PASS','PASS'])
        self.assertEqual([x['result'] for x in result],['PASS','PASS']);self.assertEqual(attempts,2);self.assertEqual(calls,0)
    def test_five_timeouts_reprogram_no_retry(self):
        result,attempts,calls=self.run_worker(['TIMEOUT']*5+['PASS'])
        self.assertEqual(attempts,6);self.assertEqual(calls,1);self.assertEqual(result[-1]['result'],'PASS')
    def test_resume_skips_complete(self):
        result,attempts,calls=self.run_worker(['PASS','PASS'],resume=True)
        self.assertEqual(len(result),2);self.assertEqual(attempts,1)
    def test_generic_output_classification(self):
        text='POLL_DONE\nsentinel 0x00000000\nRESULT kernel=0 data=0 total=99 outputs=36864 bad=0\nCHECK PASS\n'
        self.assertEqual(w.fc.classify(text,36864)['result'],'PASS')
        self.assertEqual(w.fc.classify(text,864)['result'],'INCOMPLETE')

if __name__=='__main__':unittest.main()
