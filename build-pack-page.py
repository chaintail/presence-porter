#!/usr/bin/env python3
"""Builds pack.html: the robot pack as one self-contained page."""
import markdown, base64, re, pathlib
R = pathlib.Path(__file__).parent
def md(path):
    p = R / path
    if not p.exists(): return None
    s = p.read_text()
    s = re.sub(r'^English · .*$|^.*· \[ไทย\].*$|^\[English\].*$', '', s, flags=re.M)            # language link rows
    s = re.sub(r'\[([^\]]+)\]\((?!https?://)[^)]+\)', r'\1', s)                                   # relative links -> text
    return markdown.markdown(s, extensions=['tables', 'fenced_code'])
def img(path):
    return 'data:image/jpeg;base64,' + base64.b64encode((R / path).read_bytes()).decode()
LANGS = [('en', 'English', ''), ('th', 'ไทย', '.th'), ('zh', '繁體中文', '.zh-TW')]
DOCS = [('guide', 'Bench guide', 'README{}.md'), ('wiring', 'Wiring', 'WIRING{}.md'),
        ('parts', 'Parts table and servo power', 'BOM{}.md'), ('mech', 'Arm, mount and saddle', 'mechanics/README{}.md')]
QUICK = [('Bedside unit on the Wio Terminal', 'firmware/wio_bedside/QUICK-GUIDE.en.md'),
         ('Posture sensor on the Wio Terminal', 'firmware/wio_posture/QUICK-GUIDE.en.md'),
         ('Privacy switch on the XIAO', 'firmware/privacy_gate/QUICK-GUIDE.en.md')]
svg = (R / 'wiring.svg').read_text(); svg = svg[svg.index('<svg'):]
out = []
for key, title, pat in DOCS:
    blocks = []
    for code, _, suf in LANGS:
        h = md(pat.format(suf))
        if h is None and code != 'en': h = md(pat.format(''))
        blocks.append(f'<div class="l l-{code}">{h}</div>')
    extra = f'<div class="svg">{svg}</div>' if key == 'wiring' else ''
    if key == 'parts': extra = '<p class="note"><a href="https://shared.claude.do/public/presence-order.html">Open the order checklist</a>: the current list to buy from, including the replacement XIAO board and bought parts that replace the printed ones.</p>'
    if key == 'mech': extra = '<p class="note">No printer free? The order checklist has a section of bought brackets, a servo arm and a project box that replace the three printed parts.</p>'
    out.append(f'<section id="{key}"><h1>{title}</h1>{extra}{"".join(blocks)}</section>')
quick = ''.join(f'<details><summary>{t}</summary>{md(p)}</details>' for t, p in QUICK)
nav = ''.join(f'<a href="#{k}">{t}</a>' for k, t, _ in [('top', 'Porter', '')] + DOCS + [('fw', 'Firmware', '')])
langs = ''.join(f'<button data-l="{c}">{n}</button>' for c, n, _ in LANGS)
html = f'''<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Porter · build pack</title><style>
:root{{--bg:#0b1220;--card:#131c2e;--line:#24304a;--ink:#e8eefc;--dim:#93a1bd;--acc:#5ec8ff;--ok:#3ddc97}}
*{{box-sizing:border-box}}html{{scroll-behavior:smooth}}body{{margin:0;background:var(--bg);color:var(--ink);font:16px/1.6 system-ui,-apple-system,"Noto Sans Thai","Noto Sans TC",sans-serif}}
header{{position:sticky;top:0;z-index:5;background:#0b1220ee;backdrop-filter:blur(8px);border-bottom:1px solid var(--line);padding:8px 14px;display:flex;gap:10px;align-items:center;overflow-x:auto;white-space:nowrap}}
header a{{color:var(--dim);text-decoration:none;font-size:14px;padding:4px 6px}}header a:hover{{color:var(--ink)}}
.lang{{margin-left:auto;display:flex;gap:4px}}.lang button{{font:inherit;font-size:13px;background:none;color:var(--dim);border:1px solid var(--line);border-radius:999px;padding:3px 10px;cursor:pointer}}.lang button.on{{background:var(--ok);color:#04130c;border-color:var(--ok);font-weight:700}}
main{{max-width:900px;margin:auto;padding:18px 16px 80px}}section{{margin:0 0 44px;scroll-margin-top:60px}}
h1{{font-size:26px;margin:26px 0 10px}}h2{{font-size:19px;margin:26px 0 8px;color:var(--acc)}}h3{{font-size:16px}}
.hero h1{{font-size:34px;margin:8px 0}}.hero p{{color:var(--dim);max-width:62ch}}
figure{{margin:16px 0}}figure img{{width:100%;border-radius:14px;border:1px solid var(--line);display:block}}figcaption{{color:var(--dim);font-size:14px;margin-top:6px}}
table{{border-collapse:collapse;width:100%;display:block;overflow-x:auto;font-size:14px;margin:12px 0}}th,td{{border:1px solid var(--line);padding:6px 9px;text-align:left;vertical-align:top}}th{{background:var(--card)}}
a{{color:var(--acc)}}code{{background:#0e1626;border-radius:5px;padding:1px 5px;font-size:.92em}}pre{{background:#0e1626;border:1px solid var(--line);border-radius:10px;padding:12px;overflow-x:auto}}pre code{{padding:0;background:none}}
.note{{background:var(--card);border:1px solid var(--line);border-left:4px solid var(--ok);border-radius:10px;padding:10px 14px}}
.svg{{background:#fff;border-radius:12px;padding:8px;margin:12px 0;overflow-x:auto}}.svg svg{{max-width:100%;height:auto;display:block;margin:auto}}
details{{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:10px 14px;margin:8px 0}}summary{{cursor:pointer;font-weight:650}}
.btn{{display:inline-block;background:var(--ok);color:#04130c;font-weight:700;text-decoration:none;border-radius:10px;padding:10px 16px;margin:6px 8px 6px 0}}.btn.s{{background:var(--card);color:var(--ink);border:1px solid var(--line)}}
.l{{display:none}}body.en .l-en,body.th .l-th,body.zh .l-zh{{display:block}}
ul.k{{padding-left:20px}}ul.k li{{margin:4px 0}}
</style></head><body class="en"><header>{nav}<div class="lang">{langs}</div></header><main>
<section id="top" class="hero"><h1>Porter</h1>
<p>A bench-top lift that raises the shoulders of a weighted doll from lying to sitting, measures how hard it pushes, and stops by itself at a force limit. One servo, one rigid lever, one load cell.</p>
<p><a class="btn" href="https://shared.claude.do/public/presence-order.html">Order checklist</a><a class="btn s" href="https://shared.claude.do/public/presence-robot.zip">Download firmware and files (zip)</a></p>
<figure><img src="{img('concept/porter-lift.jpg')}" alt="Porter: plywood base, servo with a short lever arm and load cell, padded saddle under the doll's shoulders, two force pads, force display and emergency stop"><figcaption>The build. A person asks for up or down; the load cell on the arm sets the limit. The capacitor at the servo plug is 1000 µF.</figcaption></figure>
<figure><img src="{img('concept/porter-remote.jpg')}" alt="Operator desk with laptop, ball and gamepad on the left; the lift with the doll and bedside screen on the right; arrows for commands and force"><figcaption>Remote use. The ball or a gamepad asks for up or down over Wi-Fi, the force comes back to the chart, and the bedside screen shows who is watching.</figcaption></figure>
<ul class="k"><li><b>Servo</b> DS3225 or DS3218 turns the lever; <b>load cell</b> 5 kg with HX711 sits on the lever and reads the push on the doll.</li>
<li><b>Two force pads</b> under the doll's arms report a hold in the wrong place.</li>
<li><b>Wio Terminal</b> shows the force as a bar and carries the up, down and stop controls; an <b>emergency stop</b> switch cuts in at the base.</li>
<li><b>ESP32</b> drives the servo and reads the sensors; the Wio alone can do both.</li></ul></section>
{"".join(out)}
<section id="fw"><h1>Firmware</h1><p>All sketches are in the zip under <code>firmware/</code>, for the Arduino IDE.</p>
<table><tr><th>Sketch</th><th>Board</th><th>What it does</th></tr>
<tr><td><code>lift_esp32</code></td><td>ESP32 dev board</td><td>Servo, load cell, pads, force limit, Wi-Fi and USB link</td></tr>
<tr><td><code>wio_display</code></td><td>Wio Terminal</td><td>Force bar and controls; can run the lift alone</td></tr>
<tr><td><code>wio_bedside</code></td><td>Wio Terminal</td><td>Bedside unit: who is watching, privacy state, stop</td></tr>
<tr><td><code>wio_posture</code></td><td>Wio Terminal</td><td>Posture sensor for the game</td></tr>
<tr><td><code>privacy_gate</code></td><td>XIAO ESP32-S3</td><td>Physical privacy switch</td></tr></table>{quick}</section>
</main><script>
const set=l=>{{document.body.className=l;document.querySelectorAll('.lang button').forEach(b=>b.classList.toggle('on',b.dataset.l===l));localStorage.setItem('porter-pack-lang',l)}};
document.querySelectorAll('.lang button').forEach(b=>b.onclick=()=>set(b.dataset.l));
set(localStorage.getItem('porter-pack-lang')||(navigator.language.startsWith('th')?'th':navigator.language.startsWith('zh')?'zh':'en'));
</script></body></html>'''
(R / 'pack.html').write_text(html); print(len(html) // 1024, 'KiB')
