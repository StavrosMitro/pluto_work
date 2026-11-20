"""Offline worker tests: no subprocess, serial, JTAG or real controller lock."""
import contextlib
import copy
import importlib.util
import io
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('fc_worker',HERE/'worker.py')
worker=importlib.util.module_from_spec(spec);spec.loader.exec_module(worker)


def output(extra='',bad=0,records=1):
    return ('POLL_DONE final=0x00000000\nsentinel 0x00000000\ntrap_flag 0x00000000\n'+
            ('RESULT kernel=0 data=0 total=123 outputs=3200 bad=%d\n'%bad)*records+
            ('CHECK FAIL\n' if bad else 'CHECK PASS\n')+extra)


class WorkerTests(unittest.TestCase):
    def test_single_valid_result(self):
        self.assertEqual(worker.classify(output(),3200)['result'],'PASS')

    def test_two_results_cannot_pass(self):
        self.assertEqual(worker.classify(output(records=2),3200)['result'],'INCOMPLETE')

    def test_wrong_output_shape_cannot_pass(self):
        self.assertEqual(worker.classify(output(),16384)['result'],'INCOMPLETE')

    def test_timeout_wins_over_partial_pass(self):
        self.assertEqual(worker.classify(output('still running/hung\n'),3200)['result'],'TIMEOUT')

    def test_trap(self):
        text=output().replace('trap_flag 0x00000000','trap_flag 0x7a7a7a7a')
        self.assertEqual(worker.classify(text,3200)['result'],'TRAP')

    def test_numerical_fail(self):
        self.assertEqual(worker.classify(output(bad=1),3200)['result'],'NUMERICAL_FAIL')

    def test_real_readiness_source_preflight(self):
        ready=json.loads((HERE/'READY.json').read_text())
        selected=worker.selection(ready)
        self.assertEqual(len(selected),191)
        self.assertEqual(len({t['image_key'] for t in selected}),142)
        changed=copy.deepcopy(ready)
        name=next(iter(changed['drivers_sha256']))
        changed['drivers_sha256'][name]='bad'
        with self.assertRaises(AssertionError):worker.selection(changed)
        changed=copy.deepcopy(ready);changed['worker_sha256']='bad'
        with self.assertRaises(AssertionError):worker.selection(changed)
        changed=copy.deepcopy(ready)
        helper=next(iter(changed['board_helper_hashes']));changed['board_helper_hashes'][helper]='bad'
        with self.assertRaises(AssertionError):worker.selection(changed)

    def exercise(self,outcomes,execute=True,resume=False):
        events=[]
        tasks=[dict(task_id=i,row=dict(layer='fc2',operation='fwd',bitstream='L4_V512'),
                    binary_sha256='testhash',image_key='testimage') for i in range(2)]
        class FakeBoard:
            def __init__(self,out,inventory=None):self.current_tag=None;events.append('construct')
            def initialize(self):events.append('initialize')
            def step(self,cmd):events.append('reset')
            def stage(self,task,d):
                events.append(('stage',task['task_id']))
                for name in ('study.bin','study.bin.gz','package.tar.gz','payload.bin'):(d/name).write_bytes(b'test')
                return d/'study.bin','remote'
            def attempt(self,task,binary,remote,d,force_program):
                tag=task['row']['bitstream'];program=force_program or self.current_tag!=tag
                events.append(('attempt',task['task_id'],force_program,program))
                status=outcomes.pop(0)
                self.current_tag=tag if status=='PASS' else None
                return dict(result=status,records=[['0','0','123','3200','0']] if status=='PASS' else [],
                            timeout_seconds=8,programmed_pl=program)
        with tempfile.TemporaryDirectory(prefix='fc_worker_test_') as tmp:
            root=Path(tmp);(root/'results/conv/fpga/logs').mkdir(parents=True)
            ready=root/'ready.json';ready.write_text('{}')
            out=root/'runs';argv=['worker','--ready',str(ready),'--out-dir',str(out)]
            if execute:argv+=['--execute']
            with patch.object(worker,'ROOT',root),patch.object(worker,'selection',return_value=tasks),\
                 patch.object(worker,'Board',FakeBoard),patch('sys.argv',argv),contextlib.redirect_stdout(io.StringIO()):
                worker.main()
                if resume:worker.main()
            results=json.loads((out/'RESULTS.json').read_text()) if execute else []
            if execute:
                self.assertEqual(json.loads((out/'status.json').read_text())['phase'],'finished')
                self.assertFalse(list(out.glob('fc*/study.bin')))
            return events,results

    def test_dry_run_has_no_board_access(self):
        events,_=self.exercise([],False)
        self.assertEqual(events,[])

    def test_timeout_retries_once_with_fresh_pl_then_keeps_same_pl(self):
        events,results=self.exercise(['TIMEOUT','PASS','PASS'])
        attempts=[e for e in events if isinstance(e,tuple) and e[0]=='attempt']
        self.assertEqual(attempts,[('attempt',0,False,True),('attempt',0,True,True),('attempt',1,False,False)])
        self.assertEqual([a['result'] for a in results[0]['attempts']],['TIMEOUT','PASS'])
        self.assertTrue(results[0]['recovered_after_timeout'])

    def test_persistent_timeout_stops_at_two_attempts_then_recovers_next_task(self):
        events,results=self.exercise(['TIMEOUT','TIMEOUT','PASS'])
        attempts=[e for e in events if isinstance(e,tuple) and e[0]=='attempt']
        self.assertEqual(len(attempts),3)
        self.assertEqual(attempts[-1],('attempt',1,False,True))
        self.assertEqual(results[0]['result'],'TIMEOUT')
        self.assertEqual(len(results[0]['attempts']),2)

    def test_resume_does_not_repeat_completed_tasks(self):
        events,results=self.exercise(['PASS','PASS'],resume=True)
        self.assertEqual(len([e for e in events if isinstance(e,tuple) and e[0]=='attempt']),2)
        self.assertEqual(len(results),2)


if __name__=='__main__':unittest.main()
