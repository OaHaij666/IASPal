"""Offline desktop client. Only the Tk thread touches widgets and dialogs."""
import json
import os
import queue
import subprocess
import sys
import tempfile
import tkinter as tk
from concurrent.futures import ThreadPoolExecutor
from resources import ASSETS
from pathlib import Path
from tkinter import filedialog, font, messagebox, ttk
from types import SimpleNamespace

from shader_policy import CustomShaderError

PAPER = '#ffffff'
BG = '#f1f5f6'
INK = '#153438'
MUTED = '#526d73'
TEAL = '#08796e'
LINE = '#d7e3e5'
MINT = '#e0f5ef'
AMBER = '#985500'
RED = '#ae2d32'


def open_folder(folder):
    """The file manager must not load the frozen app's private libraries."""
    if sys.platform == 'win32':
        os.startfile(str(folder))
    else:
        env = os.environ.copy()
        if getattr(sys, 'frozen', False):
            env['LD_LIBRARY_PATH'] = env.get('LD_LIBRARY_PATH_ORIG', '')
        subprocess.Popen(['xdg-open', str(folder)], env=env)


class Window:
    def __init__(self, root, prepare, build, source=None, profile=None, materials=None, face=None):
        self.root, self.prepare, self.build = root, prepare, build
        self.worker = ThreadPoolExecutor(max_workers=1)
        self.busy = self.closing = False
        self.prepared = self.temp = self.input = self.result = None
        self.profile = Path(profile) if profile else None
        self.materials = Path(materials) if materials else None
        self.face = Path(face) if face else None
        self.notice = ''
        self.lockable = []
        self.physics, self.selected_only = tk.BooleanVar(), tk.BooleanVar()
        self.scale = tk.StringVar()
        self._style()
        root.title('IASPal   ·   幻兽帕鲁人物模组转换器')
        root.configure(bg=BG)
        root.protocol('WM_DELETE_WINDOW', self.close)
        width = min(self.px(900), root.winfo_screenwidth() - 24)
        height = min(self.px(665), root.winfo_screenheight() - 80)
        root.geometry(f'{width}x{height}')
        root.minsize(min(width, self.px(710)), min(height, self.px(430)))
        root.columnconfigure(0, weight=1)
        root.rowconfigure(1, weight=1)
        self._header()
        self._scroll()
        self._footer()
        self.welcome()
        root.bind('<Control-o>', lambda e: self.pick())
        root.bind('<Control-s>', lambda e: self.export())
        if source:
            root.after_idle(self.load, Path(source))

    def _style(self):
        scale = max(1., self.root.winfo_fpixels('1i') / 96)
        self.px = lambda n: round(n * scale)
        available = set(font.families(self.root))
        family = next((f for f in ('Microsoft YaHei UI', 'Microsoft YaHei',
                                   'Noto Sans CJK SC', 'WenQuanYi Micro Hei')
                       if f in available), font.nametofont('TkDefaultFont').actual('family'))
        self.font = (family, 11)
        self.small = (family, 10)
        self.bold = (family, 11, 'bold')
        self.subtitle = (family, 13, 'bold')
        self.title = (family, 17, 'bold')
        self.root.option_add('*TCombobox*Listbox.font', self.font)
        style = ttk.Style(self.root)
        style.theme_use('clam')
        style.configure('.', font=self.font, foreground=INK, background=PAPER)
        style.configure('TButton', font=self.bold, borderwidth=0, focuscolor=TEAL,
                        background='#eaf1f2', padding=(self.px(15), self.px(8)))
        style.map('TButton', background=[('active', '#dcebed')])
        style.configure('Run.TButton', background=TEAL, foreground=PAPER, focuscolor=PAPER)
        style.map('Run.TButton', background=[('disabled', '#cddcde'), ('active', '#056359')],
                  foreground=[('disabled', MUTED)])
        style.configure('Link.TButton', background=PAPER, foreground=TEAL,
                        padding=(self.px(6), self.px(5)), font=self.small)
        style.map('Link.TButton', background=[('active', MINT)])
        style.configure('TCheckbutton', font=self.small, indicatorbackground=PAPER,
                        indicatorcolor=PAPER, padding=self.px(3))
        style.map('TCheckbutton', background=[('active', MINT)],
                  indicatorbackground=[('selected', MINT)])
        for name in ('TCombobox', 'TEntry'):
            style.configure(name, padding=self.px(6), bordercolor=LINE, arrowcolor=TEAL,
                            arrowsize=self.px(14), lightcolor=PAPER, darkcolor=PAPER)
            style.map(name, bordercolor=[('focus', TEAL), ('active', '#87c3bc')],
                      background=[('readonly', PAPER)], fieldbackground=[('readonly', PAPER)],
                      selectbackground=[('readonly', PAPER)], selectforeground=[('readonly', INK)])
        style.configure('Horizontal.TProgressbar', background=TEAL, troughcolor=LINE,
                        borderwidth=0, thickness=self.px(4), lightcolor=TEAL, darkcolor=TEAL)

    def label(self, parent, text='', face=None, fg=INK, **kw):
        return tk.Label(parent, text=text, font=face or self.font, fg=fg,
                        bg=parent['bg'], anchor='w', justify='left', padx=0, pady=0, **kw)

    def button(self, parent, text, cmd, style='TButton'):
        return ttk.Button(parent, text=text, command=cmd, style=style, cursor='hand2')

    def _header(self):
        row = tk.Frame(self.root, bg=PAPER, padx=self.px(24), pady=self.px(15))
        row.grid(row=0, column=0, sticky='ew')
        img = ASSETS / 'icons' / 'iaspal.png'
        if img.exists():
            icon = tk.PhotoImage(file=img)
            self.root.iconphoto(True, icon)
            self.logo = icon.subsample(max(1, round(icon.width()/self.px(40))))
            self.label(row, image=self.logo).pack(side='left', padx=(0, self.px(10)))
        self.label(row, 'IASPal', self.title).pack(side='left')
        self.tagline = self.label(row, 'Helldivers 2    →    幻兽帕鲁', self.small, MUTED)
        self.tagline.pack(side='left', padx=self.px(16))
        row.bind('<Configure>', self._fit_header)
        self.new = self.button(row, '更换人物包', self.pick)
        self.directory = self.button(row, '选择目录', lambda: self.pick(True), 'Link.TButton')
        self.profile_btn = self.button(row, '导入修复配置', self.pick_profile, 'Link.TButton')
        self.profile_btn.pack(side='right')
        self.materials_btn = self.button(row, '补充材质包', self.pick_materials, 'Link.TButton')
        self.materials_btn.pack(side='right')
        self.face_btn = self.button(row, '补充表情包', self.pick_face, 'Link.TButton')
        self.face_btn.pack(side='right')

    def _fit_header(self, event):
        if event.width < self.px(940):
            self.tagline.pack_forget()
        elif not self.tagline.winfo_manager():
            self.tagline.pack(side='left', padx=self.px(16))

    def _scroll(self):
        frame = tk.Frame(self.root, bg=BG)
        frame.grid(row=1, column=0, sticky='nsew')
        frame.rowconfigure(0, weight=1)
        frame.columnconfigure(0, weight=1)
        self.canvas = tk.Canvas(frame, bg=BG, highlightthickness=0, yscrollincrement=self.px(12))
        self.canvas.grid(row=0, column=0, sticky='nsew')
        self.scroll = ttk.Scrollbar(frame, orient='vertical', command=self.canvas.yview)
        self.canvas.configure(yscrollcommand=self.scroll.set)
        self.page = tk.Frame(self.canvas, bg=BG, padx=self.px(23), pady=self.px(18))
        self.page.columnconfigure(0, weight=1)
        self.page_id = self.canvas.create_window(0, 0, window=self.page, anchor='nw')
        self.canvas.bind('<Configure>', self._layout)
        self.page.bind('<Configure>', self._layout)
        for event in ('<MouseWheel>', '<Button-4>', '<Button-5>'):
            self.root.bind(event, self._wheel)
        self.root.bind('<FocusIn>', self._reveal)

    def _layout(self, event=None):
        w, h = self.canvas.winfo_width(), self.canvas.winfo_height()
        needed = self.page.winfo_reqheight()
        # A fixed canvas item height hides subsequent geometry requests from long
        # option lists. Let the model page request its own height.
        self.canvas.itemconfigure(self.page_id, width=w, height=0 if self.prepared else h)
        self.canvas.configure(scrollregion=(0, 0, w, max(h, needed)))
        if needed > h:
            self.scroll.grid(row=0, column=1, sticky='ns')
        else:
            self.scroll.grid_remove()

    def _wheel(self, event):
        if event.num == 4 or event.delta > 0:
            self.canvas.yview_scroll(-4, 'units')
        else:
            self.canvas.yview_scroll(4, 'units')

    def _reveal(self, event):
        if not str(event.widget).startswith(str(self.page) + '.'):
            return
        y = event.widget.winfo_rooty() - self.canvas.winfo_rooty()
        delta = y if y < 0 else max(0, y + event.widget.winfo_height() - self.canvas.winfo_height())
        if delta:
            self.canvas.yview_moveto((self.canvas.canvasy(0) + delta) / self.page.winfo_height())

    def _footer(self):
        frame = tk.Frame(self.root, bg=PAPER, padx=self.px(24), pady=self.px(16))
        frame.grid(row=3, column=0, sticky='ew')
        frame.columnconfigure(0, weight=1)
        self.status = self.label(frame, '', self.small, MUTED, width=1)
        self.status.grid(row=0, column=0, sticky='ew')
        self.status.bind('<Configure>', lambda e: self.status.configure(wraplength=max(50, e.width)))
        self.detail = self.button(frame, '查看详情', self.details, 'Link.TButton')
        self.folder = self.button(frame, '打开目录', self.reveal)
        self.save = self.button(frame, '导出安装包…', self.export, 'Run.TButton')
        self.bar = ttk.Progressbar(self.root, mode='indeterminate')

    def _clear(self):
        self.lockable.clear()
        for child in self.page.winfo_children():
            child.destroy()
        self.canvas.yview_moveto(0)
        self.page.rowconfigure(0, weight=0)
        self.folder.grid_remove()
        self.result = None

    def _message(self, text, fg=MUTED, notice=''):
        self.status.configure(text=text, fg=fg)
        self.notice = notice
        if notice:
            self.detail.grid(row=0, column=1, padx=self.px(8))
        else:
            self.detail.grid_remove()

    def welcome(self):
        self._clear()
        self._layout()
        self._extra_buttons()
        self.save.grid_remove()
        self.new.pack_forget()
        self.directory.pack_forget()
        self.page.rowconfigure(0, weight=1)
        panel = tk.Frame(self.page, bg=PAPER)
        panel.grid(row=0, column=0, sticky='nsew')
        center = tk.Frame(panel, bg=PAPER)
        center.place(relx=.5, rely=.48, anchor='center')
        self.label(center, '普通护甲替换    /    IAS 2.x', self.bold, TEAL).pack()
        self.label(center, '将 HD2 人物包转换为帕鲁模组', self.title).pack(pady=self.px(10))
        self.label(center, '支持 ZIP、7z、Patch 或目录，自动识别护甲、体型和差分。', self.font, MUTED).pack()
        row = tk.Frame(center, bg=PAPER)
        row.pack(pady=(self.px(25), self.px(10)))
        self.button(row, '打开人物包…', self.pick, 'Run.TButton').pack(side='left', padx=self.px(6))
        self.button(row, '选择目录…', lambda: self.pick(True)).pack(side='left', padx=self.px(6))
        self.lockable.extend(row.winfo_children())
        self._message('仅支持 HD2 原版材质。离线转换无需 Blender 或 UE，游戏内需要 UE4SS。')
        if self.profile or self.materials or self.face:
            self._message(self._extras(), TEAL)

    def _extra_buttons(self):
        self.profile_btn.configure(text='移除修复配置' if self.profile else '导入修复配置')
        self.face_btn.configure(text='移除表情包' if self.face else '补充表情包')
        self.materials_btn.configure(text='移除材质包' if self.materials else '补充材质包')

    def _extras(self):
        return '    /    '.join(f'{role}   {file.name}' for role, file in
                              [('表情包', self.face), ('材质包', self.materials), ('修复配置', self.profile)] if file)

    def pick(self, folder=False):
        if self.busy:
            return
        options = dict(parent=self.root, title='选择 HD2 普通护甲或 IAS 人物包')
        if self.input:
            options['initialdir'] = str(self.input.parent)
        if folder:
            name = filedialog.askdirectory(**options, mustexist=True)
        else:
            name = filedialog.askopenfilename(**options, filetypes=[
                ('HD2 人物包', ('*.7z', '*.zip', '*.7Z', '*.ZIP', '*.patch_*')), ('全部文件', '*')])
        if name:
            self.load(Path(name))

    def pick_face(self):
        if self.busy:
            return
        if self.face:
            self.face = None
        else:
            name = filedialog.askopenfilename(parent=self.root, title='选择 HD2FF FaceProfile 表情包',
                filetypes=[('表情包', ('*.7z', '*.zip', '*.7Z', '*.ZIP', '*.patch_*'))])
            if not name:
                return
            self.face = Path(name)
        if self.input:
            self.load(self.input)
        else:
            self.welcome()

    def pick_materials(self):
        if self.busy:
            return
        if self.materials:
            self.materials = None
        else:
            name = filedialog.askopenfilename(parent=self.root, title='选择配套的材质补丁包',
                filetypes=[('材质包', ('*.7z', '*.zip', '*.7Z', '*.ZIP'))])
            if not name:
                return
            self.materials = Path(name)
        if self.input:
            self.load(self.input)
        else:
            self.welcome()

    def pick_profile(self):
        if self.busy:
            return
        if self.profile:
            self.profile = None
        else:
            name = filedialog.askopenfilename(parent=self.root, title='导入修复配置',
                                              filetypes=[('JSON 配置', '*.json')])
            if not name:
                return
            self.profile = Path(name)
        if self.input:
            self.load(self.input)
        else:
            self.welcome()
            self._lock(False)

    def load(self, source):
        if self.busy:
            return
        # An optional patch and repair profile belong to one source only.
        if self.input and Path(source) != self.input:
            self.materials = self.profile = self.face = None
        self.prepared = None
        self.input = Path(source)
        if self.temp:
            self.temp.cleanup()
        self.temp = tempfile.TemporaryDirectory(prefix='iaspal-input-')
        work = Path(self.temp.name)
        self.welcome()
        self._message('正在读取人物包，分析骨架与差分…', TEAL)
        def analyze():
            if self.face:
                return self.prepare(self.input, work, self.profile, self.materials, self.face)
            if self.materials:
                return self.prepare(self.input, work, self.profile, self.materials)
            if self.profile:
                return self.prepare(self.input, work, self.profile)
            return self.prepare(self.input, work)
        self.task(analyze, self.show_model, '分析失败')

    def show_model(self, prepared):
        self._clear()
        _, _, m, ph = prepared
        model, plan = m['model'], m.get('_plan', {})
        self.equipment = model.get('equipment') if '_stock' in m else None
        self.plan = plan
        self.new.pack(side='right', padx=self.px(10))
        self.directory.pack(side='right')
        self.save.grid(row=0, column=3, padx=(self.px(12), 0))
        summary = tk.Frame(self.page, bg=BG)
        summary.grid(row=0, column=0, sticky='ew', pady=(0, self.px(14)))
        summary.columnconfigure(0, weight=1)
        self.label(summary, model['name'], self.title, width=1).grid(row=0, column=0, sticky='ew')
        author = m.get('author') or model.get('author')
        source = '    /    '.join(map(str, filter(None, (
            'HD2 普通护甲' if self.equipment else '', author, m.get('version'), self.input.name))))
        self.label(summary, source, self.small, MUTED, width=1).grid(row=1, column=0, sticky='ew')
        self.button(summary, '导出诊断…', self.diagnose).grid(row=0, column=1, rowspan=2,
                                                           padx=self.px(10))
        self.button(summary, '恢复推荐设置', self.reset).grid(row=0, column=2, rowspan=2)
        self.lockable.extend(summary.grid_slaves(column=1) + summary.grid_slaves(column=2))

        columns = tk.Frame(self.page, bg=BG)
        columns.grid(row=1, column=0, sticky='ew')
        columns.columnconfigure(0, weight=4, uniform='section')
        columns.columnconfigure(1, weight=6, uniform='section')
        def panel(i, title):
            card = tk.Frame(columns, bg=PAPER, padx=self.px(18), pady=self.px(14))
            card.grid(row=0, column=i, sticky='nsew', padx=(self.px(14*i), 0))
            card.columnconfigure(1, weight=1)
            self.label(card, title, self.subtitle).grid(row=0, column=0, columnspan=2, sticky='w',
                                                       pady=(0, self.px(8)))
            return card

        settings = panel(0, '转换设置')
        self.pickers = []
        def select(frame, row, title, entries, default, width):
            self.label(frame, title, self.small, wraplength=self.px(width)).grid(
                row=row, column=0, sticky='w', padx=(0, self.px(12)))
            keys = list(entries)
            labels = list(entries.values())
            if len(set(labels)) < len(labels):
                labels = [f'{text}  ({i})' for i, text in enumerate(labels, 1)]
            combo = ttk.Combobox(frame, values=labels, state='readonly',
                                 width=1, font=self.small)
            combo.grid(row=row, column=1, sticky='ew', pady=self.px(5))
            combo.current(keys.index(default))
            combo.bind('<<ComboboxSelected>>', self.changed)
            # Scrolling a long set of groups must not change the active variant.
            for event in ('<MouseWheel>', '<Button-4>', '<Button-5>'):
                combo.bind(event, lambda e: (self._wheel(e), 'break')[1])
            if len(keys) == 1 and keys[0] == '无独立头部':
                combo.state(['disabled'])
            else:
                self.lockable.append(combo)
            self.pickers.append((combo, keys, default))
        for i, (domain, name) in enumerate((('body', '身体方案'), ('head', '头部方案')), 1):
            values = model['shapes'][domain]
            key = plan.get(domain) or next(iter(values))
            labels = {k: k + ('   推荐' if k == key and k != '无独立头部' and plan.get('valid') else '') for k in values}
            if self.equipment:
                name = '初始护甲' if domain == 'body' else '配套头部'
                labels = {k: self.equipment[domain].get(k,{}).get('label',k) for k in values}
            select(settings, i, name, labels, key, 75)
        self.label(settings, '模型比例', self.small).grid(row=3, column=0, sticky='w')
        self.ratio = ttk.Entry(settings, textvariable=self.scale, width=1, font=self.small)
        self.ratio.grid(row=3, column=1, sticky='ew', pady=self.px(5))
        self.ratio.bind('<KeyRelease>', self.changed)
        self.lockable.append(self.ratio)
        self.scale_hint = self.label(settings, '', self.small, MUTED, wraplength=self.px(215))
        self.scale_hint.grid(row=4, column=0, columnspan=2, sticky='w', pady=(0, self.px(10)))
        for i, (text, var) in enumerate((('保留附加骨物理' if ph else '未检测到附加骨物理', self.physics),
                                          ('仅导出当前组合', self.selected_only)), 5):
            item = ttk.Checkbutton(settings, text=text, variable=var, command=self.changed)
            item.grid(row=i, column=0, columnspan=2, sticky='w', pady=self.px(3))
            if var is self.physics and not ph:
                item.state(['disabled'])
            else:
                self.lockable.append(item)

        groups = [(d, g) for d, groups in model['domains'].items() if d in ('head', 'body')
                  for g in groups]
        variants = panel(1, '衣橱中的护甲与体型' if self.equipment else f'初始差分   ·   {len(groups)} 组')
        self.groups = []
        self.route_sources = []
        for i, (domain, group) in enumerate(groups, 1):
            self.groups.append(group['id'])
            sources = {source for option in group['options'] for source in option.get('routes', {})}
            self.route_sources.append((domain, sources))
            select(variants, i, group['label'], {o['id']: o['label'] for o in group['options']},
                   group['default'], 163)
        self.note = self.label(variants, '', self.small, MUTED, wraplength=self.px(326))
        self.note.grid(row=len(groups)+1, column=0, columnspan=2, sticky='w', pady=(self.px(7), 0))
        self.prepared = prepared
        self.reset()
        self.root.after_idle(self._layout)

    def reset(self):
        if self.busy:
            return
        if self.equipment:
            self._heads(self.plan['body'],self.plan['head'])
        for menu, keys, default in self.pickers:
            menu.current(keys.index(default))
        self.scale.set(str(self.plan.get('scale') or ''))
        self.physics.set(bool(self.prepared[-1]) and self.plan.get('physics', True))
        self.selected_only.set(self.plan.get('selected_only', False))
        self.changed()

    def choices(self):
        return [keys[menu.current()] for menu, keys, _ in self.pickers]

    def _heads(self, body, current):
        box, keys, default = self.pickers[1]
        allowed = self.equipment['body'][body]['heads']
        if keys != allowed:
            labels = [self.equipment['head'].get(h,{}).get('label',h) for h in allowed]
            box.configure(values=labels)
            self.pickers[1] = (box,allowed,default)
        box.current(allowed.index(current) if current in allowed else 0)
        box.state(['disabled' if len(allowed)==1 else '!disabled'])

    def _filter_groups(self):
        # A group can reference sources present only on a different IAS shape.
        body, head, *_ = self.choices()
        if self.equipment:
            self._heads(body,head)
            self.enabled = []
            return
        shapes = self.prepared[2]['model']['shapes']
        active = {'body': set(shapes['body'][body]), 'head': set(shapes['head'][head])}
        self.enabled = [bool(active[d] & sources) for d, sources in self.route_sources]
        for enabled, (box, _, _) in zip(self.enabled, self.pickers[2:]):
            box.state(['!disabled' if enabled else 'disabled'])
        if self.selected_only.get():
            text = '只打包所选部件，游戏内无法切换差分。'
        elif any(self.enabled):
            text = '其余差分也会打包。进游戏按 F4 可换装。'
        else:
            text = '当前方案没有可选差分。'
        if not all(self.enabled):
            text += '灰色选项不适用于当前方案。'
        self.note.configure(text=text)

    def _arguments(self, *, focus=True):
        self._filter_groups()
        value = self.scale.get().strip()
        try:
            scale = float(value) if value else None
            if scale is not None and not .3 < scale < 2:
                raise ValueError()
        except ValueError:
            self._message('请填写大于 0.3 且小于 2 的数字，或留空自动匹配。', RED)
            if focus:
                self.ratio.focus_set()
                self.ratio.selection_range(0, 'end')
            return None
        body, head, *choices = self.choices()
        # The presence of a progress callback tells the planner to treat an
        # empty scale box as automatic even after importing a manual scale.
        return SimpleNamespace(input=self.input, output=None, body=body, head=head,
            option=[k+'='+v for k, v, enabled in zip(self.groups, choices, self.enabled) if enabled],
            no_physics=not self.physics.get(), selected_only=self.selected_only.get(),
            scale=scale, solver=None, profile=self.profile, materials=self.materials, face=self.face,
            force=True, list=False,
            progress=lambda _: None)

    def _current(self, args):
        # The original reader predates profiles and supplied only static choices.
        if '_profile' not in self.prepared[2]:
            return self.prepared
        from convert import settings
        return settings(self.prepared, args)

    def changed(self, event=None):
        if self.busy or not self.prepared:
            return
        self.folder.grid_remove()
        args = self._arguments(focus=False)
        if not args:
            return
        try:
            plan = self._current(args)[2].get('_plan', {})
        except Exception as exc:
            self._message('预检失败   ' + str(exc)[:48], RED, str(exc))
            return
        warnings = list(plan.get('warnings', []))
        candidate = next((c for c in plan.get('candidates', [])
                          if (c['body'], c['head']) == (args.body, args.head)), {})
        if self.equipment:
            rows = [c for c in plan['candidates'] if c.get('included') and
                    (not args.selected_only or c is candidate)]
            lines = []
            for c in rows[:12]:
                label = self.equipment['body'][c['body']]['label']
                if self.equipment['body'][c['body']].get('ambiguous') or c['head']=='无独立头部':
                    label += '    /    ' + c['head']
                lines.append(label + ('    初始' if c is candidate else ''))
            if len(rows)>12:
                lines.append(f'另有 {len(rows)-12} 个组合，详见诊断。')
            hint = '游戏中按 F4 打开衣橱，在「护甲与体型」切换整套外观。' if len(rows)>1 else '只保留当前外观。'
            self.note.configure(text='\n\n'.join(lines+[hint]) if rows else '没有通过预检的组合。')
        if candidate and not candidate['valid']:
            errors = candidate.get('errors') or [candidate.get('reason') or '建议更换组合。']
            warnings = ['预检   ' + error for error in errors] + warnings
        scale = candidate.get('scale') if args.scale is None else None
        self.scale_hint.configure(text=f'留空自动匹配   {scale:.4f} 倍' if scale else '留空自动匹配比例')
        labels = {'cloth':'服装','glass':'半透明','flow':'流光','masked':'裁剪','emissive':'发光'}
        effects = candidate.get('effects',{})
        summary = '  ·  '.join(f'{label} {effects[k]}' for k,label in labels.items() if effects.get(k))
        if warnings:
            if summary:
                warnings.insert(0,summary)
            self._message(str(warnings[0])[:48], AMBER, '\n\n'.join(warnings))
        elif summary:
            self._message(summary, TEAL, '按原包材质统计。发光、裁剪、半透明和流光使用帕鲁材质近似。')
        elif self.profile or self.materials or self.face:
            self._message(self._extras(), TEAL)
        else:
            self._message('可以导出。材质效果按贴图和参数自动匹配，详情见诊断。')

    def diagnose(self):
        if self.busy or not self.prepared:
            return
        args = self._arguments()
        if not args:
            return
        name = filedialog.asksaveasfilename(
            parent=self.root, title='保存当前方案的诊断报告和修复模板',
            initialdir=str(self.input.parent), initialfile=self.input.stem+'-diagnostic.json',
            defaultextension='.json', filetypes=[('JSON 诊断', '*.json')])
        if not name:
            return
        target = Path(name)
        if target.suffix.lower() != '.json' or target.resolve() in (
                p.resolve() for p in (self.input, self.profile, self.materials, self.face) if p):
            self._message('请选择单独的 .json 文件，保留原包和修复配置。', RED)
            return
        self.folder.grid_remove()
        self._message('正在整理当前方案的诊断报告…', TEAL)
        def write():
            from convert import inspection
            data = json.dumps(inspection(self._current(args)), ensure_ascii=False, indent=2, allow_nan=False)
            with tempfile.TemporaryDirectory(dir=target.parent) as tmp:
                staged = Path(tmp) / 'report.json'
                staged.write_text(data, encoding='utf-8')
                staged.replace(target)
        def done(_):
            self.result = target
            self.folder.grid(row=0, column=2)
            self._message('已保存诊断。可交给 AI 助手排查。', TEAL,
                          name + '\n\n报告包含当前选择和预检结果。请让助手参照'
                          ' iaspal-repair Skill 和报告中的 template 字段，另存修复配置后再导入。')
        self.task(write, done, '保存诊断失败')

    def export(self):
        if self.busy or not self.prepared:
            return
        args = self._arguments()
        if not args:
            return
        target = filedialog.asksaveasfilename(
            parent=self.root, title='导出幻兽帕鲁安装包', initialdir=str(self.input.parent),
            initialfile=self.input.stem+'-Palworld.zip', defaultextension='.zip',
            filetypes=[('ZIP 安装包', '*.zip')])
        if not target:
            return
        if self.face and self.face.resolve() == Path(target).resolve():
            self._message('请选择单独的安装包路径，保留原始表情包。', RED)
            return
        if self.materials and self.materials.resolve() == Path(target).resolve():
            self._message('请选择单独的安装包路径，保留原始材质包。', RED)
            return
        status = queue.SimpleQueue()
        args.output = Path(target)
        args.progress = status.put
        self._message('正在转换网格、骨架和贴图…', TEAL)
        self.folder.grid_remove()
        def convert():
            with tempfile.TemporaryDirectory(prefix='iaspal-output-') as tmp:
                return self.build(args, Path(tmp), self.prepared)
        def done(report):
            self.result = Path(target)
            self.folder.grid(row=0, column=2)
            summary = (f"已导出   {report['bones']} 根骨骼  ·  {report['materials']} 组材质"
                       f"  ·  {report['chains']} 条物理链")
            if report.get('expressions'):
                summary += f"  ·  {len(report['expressions']['channels'])} 个表情通道"
            self._message(summary, TEAL, target + '\n\n退出游戏，把 ZIP 中的 Pal 目录合并到游戏根目录。'
                          '需要 UE4SS。进入单机世界后，按 F4 打开衣橱。\n\n' +
                          '\n\n'.join(report.get('warnings', [])))
        self.task(convert, done, '导出失败', status)

    def details(self):
        dialog = tk.Toplevel(self.root)
        dialog.title('IASPal   ·   详情')
        dialog.transient(self.root)
        dialog.configure(bg=PAPER, padx=self.px(18), pady=self.px(16))
        box = tk.Text(dialog, wrap='word', font=self.font, bg=PAPER, fg=INK,
                      height=12, width=54, borderwidth=0, highlightthickness=0)
        scroll = ttk.Scrollbar(dialog, orient='vertical', command=box.yview)
        box.configure(yscrollcommand=scroll.set)
        box.insert('1.0', self.notice)
        box.configure(state='disabled')
        scroll.pack(side='right', fill='y')
        box.pack(expand=True, fill='both')
        dialog.bind('<Escape>', lambda e: dialog.destroy())

    def reveal(self):
        if self.result:
            try:
                open_folder(self.result.parent.resolve())
            except OSError:
                messagebox.showinfo('安装包位置', str(self.result.resolve()), parent=self.root)

    def _lock(self, busy):
        self.busy = busy
        self._extra_buttons()
        for widget in [self.face_btn, self.materials_btn, self.profile_btn, self.save, self.new,
                       self.directory, *self.lockable]:
            widget.state(['disabled' if busy else '!disabled'])
        if busy:
            self.bar.grid(row=2, column=0, sticky='ew')
            self.bar.start()
        else:
            self.bar.stop()
            self.bar.grid_remove()
            if self.prepared:
                self._filter_groups()

    def task(self, fn, finish, failure, status=None):
        self._lock(True)
        job = self.worker.submit(fn)
        def poll():
            if status is not None:
                while not status.empty():
                    self._message(str(status.get_nowait()), TEAL)
            if not job.done():
                self.root.after(70, poll)
                return
            self._lock(False)
            if self.closing:
                self.close()
                return
            try:
                finish(job.result())
            except Exception as exc:
                if self.prepared is None:
                    self.welcome()
                reason = str(exc) or type(exc).__name__
                if isinstance(exc, CustomShaderError):
                    self._message('含自定义 Shader，已停止转换。请使用原版材质版本。', RED,
                                  f'{self.input}\n\n{reason}')
                    return
                self._message(f'{failure}   {reason[:54]}', RED,
                              f'{self.input}\n\n{type(exc).__name__}  {reason}\n\n'
                              '请检查人物包和所选方案。自动转换失败时，可参照 iaspal-repair Skill 制作并导入修复配置。')
        self.root.after(70, poll)

    def close(self):
        if self.busy:
            self.closing = True
            self.root.withdraw()
            return
        self.worker.shutdown()
        if self.temp:
            self.temp.cleanup()
        self.root.destroy()


def run(prepare, build, source=None, profile=None, materials=None, face=None):
    if sys.platform == 'win32':
        import ctypes
        ctypes.windll.user32.SetProcessDPIAware()
    root = tk.Tk()
    Window(root, prepare, build, source, profile, materials, face)
    root.mainloop()
