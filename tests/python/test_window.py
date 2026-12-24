"""Desktop tests. Run with a private X display or in a Windows desktop session."""
import gc
import json
import sys
import tempfile
import threading
import time
import tkinter as tk
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from window import Window
from shader_policy import CustomShaderError


class DesktopTest(unittest.TestCase):
    def setUp(self):
        # Finalize previous Tk instances on the main thread before spinning up any workers.
        gc.collect()
        try:
            self.root = tk.Tk()
        except tk.TclError as exc:
            self.skipTest(str(exc))
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.input = Path(self.temp.name) / '测试人物.7z'
        self.output = self.input.with_suffix('.zip')
        self.profile = self.input.with_suffix('.json')
        self.calls = []
        self.ui = Window(self.root, self.prepare, self.build)
        self.addCleanup(self.ui.close)
        self.root.update()

    def prepare(self, path, work, profile=None):
        self.assertNotEqual(threading.current_thread(), threading.main_thread())
        self.assertTrue(work.is_dir())
        if profile and profile != self.profile:
            raise ValueError('配置文件不匹配')
        groups = [dict(id=str(n), label='测试部件 ' + str(n), default='1',
                       options=[dict(id='0', label='甲', routes={f'gear{n}': 'part'}),
                                dict(id='1', label='乙')])
                  for n in range(30)]
        parts = [f'gear{n}' for n in range(30)]
        model = dict(name='测试人物', domains={'body': groups, 'head': []},
                     shapes={'body': {'0': parts, '2': parts[1:]}, 'head': {'1': []}})
        plan = dict(body='2', head='1', scale=1.2 if profile else None, physics=bool(profile),
                    selected_only=bool(profile), warnings=[], candidates=[
                        dict(body='0', head='1', valid=False, reason='不可用组合')])
        return work, {}, dict(model=model, _plan=plan), {'id': {}}

    def build(self, args, work, prepared):
        self.assertNotEqual(threading.current_thread(), threading.main_thread())
        self.assertTrue(work.is_dir())
        self.assertTrue(prepared[0].is_dir())
        self.calls.append(args)
        args.progress('正在转换…')
        if args.body == '0':
            raise ValueError('方案错误')
        return dict(bones=100, materials=10, chains=2, warnings=['材质近似'])

    def drain(self):
        end = time.monotonic() + 10
        while self.ui.busy:
            self.root.update()
            self.assertLess(time.monotonic(), end)
            time.sleep(.005)
        self.root.update()

    def test_analysis_and_export(self):
        ui = self.ui
        ui.load(self.input)
        self.drain()
        self.assertEqual(ui.choices()[:3], ['2', '1', '1'])
        self.assertTrue(ui.pickers[2][0].instate(['disabled']))
        self.assertTrue(ui.scroll.winfo_ismapped())
        box = ui.pickers[-1][0]
        box.focus_force()
        self.root.update()
        self.assertGreater(ui.canvas.yview()[0], 0)
        box.current(0)
        ui.scale.set('NaN')
        with patch('window.filedialog.asksaveasfilename', return_value=str(self.output)) as dialog:
            ui.export()
            dialog.assert_not_called()
            ui.scale.set('1.1')
            ui.export()
            self.assertTrue(ui.save.instate(['disabled']))
            self.drain()
            self.assertFalse(ui.save.instate(['disabled']))
            self.assertTrue(ui.folder.winfo_ismapped())
            self.assertIn('材质近似', ui.notice)
            self.assertEqual(self.calls[-1].option[-1], '29=0')
            self.assertEqual(len(self.calls[-1].option), 29)
            self.assertTrue(ui.pickers[2][0].instate(['disabled']))
            self.assertTrue(self.calls[-1].no_physics)
            self.assertEqual(self.calls[-1].scale, 1.1)
            ui.pickers[0][0].current(0)
            ui.changed()
            self.assertFalse(ui.pickers[2][0].instate(['disabled']))
            self.assertIn('不可用组合', ui.notice)
            ui.export()
            self.drain()
            self.assertIn('方案错误', ui.notice)
            self.assertEqual(len(self.calls[-1].option), 30)
            ui.reset()
            self.assertEqual(ui.choices()[0], '2')
            self.assertEqual(ui.choices()[-1], '1')
            self.assertFalse(ui.scale.get())

    def test_shader_refusal_clears_previous_skin_and_repair_hint(self):
        ui=self.ui
        ui.load(self.input)
        self.drain()
        self.assertIsNotNone(ui.prepared)
        error=CustomShaderError('人物包','abc.patch_7','material','0000000000000001','GPU')
        with patch.object(ui,'prepare',side_effect=error):
            ui.load(self.input)
            self.drain()
        self.assertIsNone(ui.prepared)
        self.assertFalse(ui.save.winfo_ismapped())
        self.assertIn('自定义 Shader',ui.status.cget('text'))
        self.assertIn('abc.patch_7',ui.notice)
        self.assertNotIn('修复配置',ui.notice)

    def test_failed_profile_and_recovery(self):
        ui = self.ui
        ui.profile = Path('无效.json')
        ui.load(self.input)
        self.drain()
        self.assertIn('配置文件不匹配', ui.notice)
        self.assertFalse(ui.prepared)
        ui.pick_profile()  # Remove failed profile and retry the same input.
        self.drain()
        self.assertIsNotNone(ui.prepared)
        with patch('window.filedialog.askopenfilename', return_value=str(self.profile)):
            ui.pick_profile()
        self.drain()
        self.assertTrue(ui.selected_only.get())
        self.assertEqual(ui.scale.get(), '1.2')
        self.assertTrue(ui.physics.get())
        with patch('window.filedialog.askopenfilename', return_value=str(self.input.parent/'新人物.7z')):
            ui.pick()
        self.drain()
        self.assertIsNone(ui.profile)
        self.assertFalse(ui.selected_only.get())
        self.assertFalse(ui.physics.get())

    def test_export_diagnostic(self):
        ui = self.ui
        ui.profile = self.profile
        ui.load(self.input)
        self.drain()
        report = self.input.parent / '诊断.json'
        expected = {'model': '测试人物', 'template': {'body': '2'}}
        convert = SimpleNamespace(inspection=lambda payload: expected)
        with patch('window.filedialog.asksaveasfilename', side_effect=[str(self.profile), str(report)]), \
                patch.dict(sys.modules, convert=convert):
            ui.diagnose()
            self.assertFalse(ui.busy)
            self.assertFalse(self.profile.exists())
            ui.diagnose()
            self.drain()
        self.assertEqual(json.loads(report.read_text(encoding='utf-8')), expected)
        self.assertTrue(ui.folder.winfo_ismapped())

    def test_diagnostic_uses_live_settings_for_body_only(self):
        ui = self.ui
        def prepare(*args):
            work, resources, meta, physics = self.prepare(*args)
            meta['model']['shapes']['head'] = {'无独立头部': []}
            meta['_profile'] = {}
            meta['_plan'].update(head='无独立头部', warnings=['初始预检失败'], physics=True)
            return work, resources, meta, physics

        def settings(prepared, args):
            work, resources, original, physics = prepared
            current = dict(body=args.body, head=args.head, scale=args.scale,
                           option=args.option, selected_only=args.selected_only,
                           physics=not args.no_physics)
            valid = args.selected_only and args.no_physics
            candidate = dict(body=args.body, head=args.head, valid=valid,
                             reason='' if valid else '预检失败')
            meta = dict(original, _plan=dict(candidates=[candidate], warnings=[]),
                        template=current)
            return work, resources, meta, physics

        convert = SimpleNamespace(settings=settings,
                                  inspection=lambda prepared: {'template': prepared[2]['template']})
        report = self.input.parent / '单独身体.json'
        ui.prepare = prepare
        with patch('window.filedialog.asksaveasfilename', return_value=str(report)), \
                patch.dict(sys.modules, convert=convert):
            ui.load(self.input)
            self.drain()
            self.assertIn('预检失败', ui.notice)
            self.assertTrue(ui.pickers[1][0].instate(['disabled']))
            ui.pickers[0][0].current(0)
            ui.pickers[-1][0].current(0)
            ui.scale.set('1.05')
            ui.selected_only.set(True)
            ui.physics.set(False)
            ui.changed()
            self.assertFalse(ui.notice)
            ui.diagnose()
            self.drain()
            self.assertTrue(ui.pickers[1][0].instate(['disabled']))
        data = json.loads(report.read_text(encoding='utf-8'))['template']
        self.assertEqual(data['head'], '无独立头部')
        self.assertEqual(data['body'], '0')
        self.assertEqual(data['scale'], 1.05)
        self.assertEqual(data['option'][-1], '29=0')
        self.assertTrue(data['selected_only'])
        self.assertFalse(data['physics'])

    def test_face_pack_is_retained_for_current_character_only(self):
        ui = self.ui
        face = self.input.parent / 'HD2FF_FaceProfile.zip'
        calls = []
        def prepare(path, work, profile=None, materials=None, face=None):
            calls.append(face)
            return self.prepare(path, work, profile)
        ui.prepare = prepare
        with patch('window.filedialog.askopenfilename', return_value=str(face)):
            ui.pick_face()
        ui.load(self.input)
        self.drain()
        self.assertEqual(calls[-1], face)
        self.assertIn(face.name,ui._extras())
        with patch('window.filedialog.asksaveasfilename', return_value=str(face)):
            ui.export()
        self.assertFalse(ui.busy)
        self.assertFalse(self.calls)
        ui.load(self.input.parent / '另一人物.zip')
        self.drain()
        self.assertIsNone(calls[-1])

    def test_material_patch_belongs_to_one_source_only(self):
        ui = self.ui
        patch_file = self.input.parent / '补充材质包.zip'
        calls = []
        def prepare(path, work, profile=None, materials=None):
            calls.append((path, profile, materials))
            return self.prepare(path, work, profile)
        ui.prepare = prepare
        with patch('window.filedialog.askopenfilename', return_value=str(patch_file)):
            ui.pick_materials()
        self.assertEqual(ui.materials, patch_file)
        ui.load(self.input)
        self.drain()
        self.assertEqual(calls[-1], (self.input, None, patch_file))
        with patch('window.filedialog.askopenfilename', return_value=str(self.profile)):
            ui.pick_profile()
        self.drain()
        self.assertEqual(calls[-1], (self.input, self.profile, patch_file))
        with patch('window.filedialog.asksaveasfilename', return_value=str(patch_file)):
            ui.export()
        self.assertFalse(ui.busy)
        self.assertFalse(self.calls)
        new_source = self.input.parent / '另一人物.zip'
        ui.load(new_source)
        self.drain()
        self.assertEqual(calls[-1], (new_source, None, None))


if __name__ == '__main__':
    unittest.main()
