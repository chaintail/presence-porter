const char PAGE[] PROGMEM=R"lift(
<!doctype html>
<html lang="en"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="color-scheme" content="light dark">
<title data-t>Porter · Live sensors</title>
<style>
:root{--bg:#f3f5f6;--card:#fff;--line:#d9e0e4;--grid:#e7ebee;--tx:#0f171c;--mu:#52616a;--btn:#eceff1;--force:#05896a;--limit:#cc3421;--tilt:#1766cc;--cmd:#2f3a42;--arm:#5b45cf;--ax:#c2307f;--ay:#6f7a00;--az:#5b45cf;--mot:#c25700;--padl:#9a6a00;--padr:#7353d1;--go:#1766cc;--rest:#05896a;--pause:#a86400;--halt:#cc3421;--off:#78858e;--onhalt:#fff}
@media(prefers-color-scheme:dark){:root{--bg:#0c1114;--card:#151c21;--line:#27323a;--grid:#212b32;--tx:#eef3f5;--mu:#9aa9b2;--btn:#1e282f;--force:#3fd9aa;--limit:#ff7a66;--tilt:#62b4ff;--cmd:#e3e9ec;--arm:#ab9dff;--ax:#ff6fb4;--ay:#c6d04a;--az:#ab9dff;--mot:#ff9a4a;--padl:#f2c15f;--padr:#bba8ff;--go:#62b4ff;--rest:#3fd9aa;--pause:#f2b347;--halt:#ff6a57;--off:#7f8d96;--onhalt:#10161a}}
*{box-sizing:border-box}[hidden]{display:none!important}
body{margin:0;background:var(--bg);color:var(--tx);font:16px/1.35 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;font-variant-numeric:tabular-nums}
input,button,select{font:inherit;color:inherit;background:var(--btn);border:1px solid var(--line);border-radius:8px;padding:7px 12px;min-width:0}
button{font-weight:650;cursor:pointer;touch-action:manipulation}button:disabled{opacity:.4;cursor:default}button:not(:disabled):active{filter:brightness(1.25)}
.top{display:flex;align-items:center;gap:10px 14px;flex-wrap:wrap;padding:10px 18px;border-bottom:1px solid var(--line)}
.brand{display:flex;align-items:baseline;gap:10px;margin-right:auto}h1{margin:0;font-size:24px;letter-spacing:.01em}.brand span{color:var(--mu)}
#link{display:flex;align-items:center;gap:8px;font-size:14px;color:var(--mu);max-width:22em;overflow-wrap:anywhere}
#link:before{content:"";flex:none;width:10px;height:10px;border-radius:50%;background:var(--off)}#link[data-on]:before{background:var(--rest)}
.conn{display:flex;gap:6px;flex-wrap:wrap}#url{width:12.5em}
.grid{display:grid;grid-template-columns:minmax(330px,380px) 1fr 168px;gap:14px;padding:14px 18px 8px;height:max(560px,calc(100vh - 60px))}
.status{--k:var(--off);background:var(--card);border-radius:14px;border-left:8px solid var(--k);padding:18px 20px;display:flex;flex-direction:column;gap:12px;min-height:0;overflow:auto}
[data-kind=go]{--k:var(--go)}[data-kind=rest]{--k:var(--rest)}[data-kind=pause]{--k:var(--pause)}[data-kind=halt]{--k:var(--halt)}
.lbl{font-size:13px;letter-spacing:.14em;text-transform:uppercase;color:var(--mu);font-weight:600}
#state{font-size:64px;font-weight:800;line-height:1.05;letter-spacing:-.02em;color:var(--k);white-space:nowrap;overflow:hidden}
#cause{background:color-mix(in srgb,var(--k) 14%,transparent);border-radius:10px;padding:12px 14px}#cause b{display:block;font-size:21px;line-height:1.2}#cause p{margin:6px 0 0}#hint{color:var(--mu)}
dl{margin:0;display:grid}dl div{display:flex;justify-content:space-between;align-items:baseline;gap:8px;border-top:1px solid var(--line);padding:8px 0 6px}
dt{color:var(--mu)}dd{margin:0;font-size:30px;font-weight:750;text-align:right}dd small{display:block;font-size:14px;font-weight:500;color:var(--mu)}
#grams{color:var(--force)}#grams[data-over]{color:var(--limit)}#tiltNow{color:var(--tilt)}
#warn{color:var(--pause);font-weight:650}#warn:empty{display:none}
#keys{margin-top:auto;display:grid;grid-template-columns:repeat(3,1fr);gap:8px}#keys button{padding:16px 0;font-size:20px}
#stop{background:var(--halt);color:var(--onhalt);border-color:transparent}
#charts{display:flex;flex-direction:column;gap:10px;min-height:0;grid-area:1/2}
#meter{--z:var(--force);grid-area:1/3;background:var(--card);border-radius:14px;padding:16px 12px 12px;display:flex;flex-direction:column;min-height:0}#meter[data-zone=near]{--z:var(--pause)}#meter[data-zone=over]{--z:var(--limit)}#meter[data-zone=none]{--z:var(--off)}
#pct{font-size:44px;font-weight:800;line-height:1.1;letter-spacing:-.02em;color:var(--z);white-space:nowrap;overflow:hidden}#meter small{color:var(--mu);font-size:14px}.bar{position:relative;flex:1;min-height:0;margin-top:12px}
article{background:var(--card);border-radius:14px;padding:8px 14px 6px;display:flex;flex-direction:column;flex:1 1 0;min-height:0}
article.big{flex-grow:1.8}article.mid{flex-grow:1.6}article.small{flex:none}
article>div:first-child{display:flex;justify-content:space-between;align-items:baseline;gap:4px 14px;flex-wrap:wrap;font-size:16px}
article>div>span{display:flex;gap:14px;flex-wrap:wrap}article i{font-style:normal;font-weight:650}
.plot{position:relative;flex:1;min-height:0}.small .plot{flex:none;height:46px}canvas{position:absolute;inset:0;width:100%;height:100%}
.axis{flex:none;position:relative;height:20px;margin:0 14px}
.foot{display:flex;justify-content:space-between;gap:10px;font-size:13px;color:var(--mu);padding:0 32px}
details{margin:14px 18px 24px;background:var(--card);border-radius:14px;padding:12px 16px}summary{cursor:pointer;font-weight:650}details p{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
@media(max-width:760px){.top{padding:10px 12px}.conn{width:100%}#url{flex:1 1 100%}#link{max-width:none}.grid{grid-template-columns:1fr;height:auto;padding:12px}#state{font-size:52px}
#charts,#meter{grid-area:auto}#meter{flex-flow:row wrap;align-items:baseline;gap:0 12px;padding:12px 14px}#pct{font-size:36px}.bar{flex:none;width:100%;height:68px;margin-top:6px}
article{flex:none}.plot{height:150px;flex:none}.big .plot,.mid .plot{height:200px}.small .plot{height:46px}.foot{padding:0 24px}details{margin:12px}}
</style>
<header class="top"><div class="brand"><h1>Porter</h1><span data-t>Lift · live sensors</span></div>
<div id="link" role="status">Disconnected</div>
<div class="conn"><input aria-label="WebSocket address" id="url" value="ws://192.168.4.1:81/"><button id="wifi">Wi-Fi</button><button id="serial">USB</button><button id="close" data-t>Disconnect</button>
<select id="language" aria-label="Language / ภาษา / 語言"><option value="en">English</option><option value="th">ไทย</option><option value="zh-TW">繁體中文</option></select></div></header>
<div class="grid">
<section class="status" id="panel" data-kind="off">
<div class="lbl" data-t>State</div>
<div id="state">OFFLINE</div>
<div id="cause" hidden><b id="causeTitle"></b><p id="causeText"></p><p id="hint"></p></div>
<dl><div><dt data-t>Force</dt><dd><span id="grams">— g</span><small id="limitNow"></small></dd></div>
<div id="tiltRow" hidden><dt data-t>Flap tilt</dt><dd><span id="tiltNow"></span><small id="targetNow"></small></dd></div></dl>
<div id="warn"></div>
<nav id="keys"><button disabled data-t>UP</button><button disabled id="stop" data-t>STOP</button><button disabled data-t>DOWN</button></nav>
</section>
<section id="meter" role="meter" aria-label="Force" aria-valuemin="0"><div class="lbl" data-t>Force</div><div id="pct">—</div><small data-t>of limit</small><div class="bar"><canvas id="bar"></canvas></div></section>
<main id="charts"><div class="axis"><canvas id="axis"></canvas></div></main>
</div>
<div class="foot"><span data-t>Last 15 seconds · newest at right</span></div>
<details><summary data-t>Setup · limit and calibration</summary>
<p data-t>Use at IDLE. Unload the saddle, tare, wait two seconds, then add the known mass. CAL requires USB.</p>
<p><button id="tare" data-t>Tare</button> <input style="width:6em" type="number" id="known" aria-label="Known grams" min="1" max="5000" value="500"> <button id="cal" disabled data-t>Calibrate g</button></p>
<p><input type="number" style="width:6em" id="limit" min="1" max="5000" aria-label="Limit grams" value="1200"> <button id="apply" data-t>Set limit g</button></p>
</details>
<script>
'use strict';
// Force meter: the near-limit band starts at NEAR × limit; the column's full height is TOP × limit.
const NEAR=0.75,TOP=1.25;
const el=id=>document.getElementById(id), buttons=[...document.querySelectorAll('#keys button')];
const fin=Number.isFinite, vals=k=>data.map(p=>p[k]).filter(fin);
const g=v=>fin(v)?Math.round(v)+'\u00a0g':'—\u00a0g', deg=v=>fin(v)?v.toFixed(1)+'°':'—';
const a=v=>fin(v)?(Math.abs(v)<.005?0:v).toFixed(2).replace('-','−')+'\u00a0g':'—', tk=v=>String(+v.toFixed(2)).replace('-','−');
let socket,port,reader,writer,last=-Infinity,data=[],epoch=0,events=[],cause=null,seen={};
const plots=[
 {title:'Force · g',cls:'big',series:[{k:'force_g',name:'Live',c:'force',w:3,f:g},{k:'limit_g',name:'Limit',c:'limit',dash:[9,6],f:g}],
  range:()=>[Math.min(0,...vals('force_g')),Math.max(100,...vals('force_g'),...vals('limit_g'))*1.05],ticks:5,over:true},
 {title:'Flap tilt · °',show:()=>seen.tilt,series:[{k:'tiltTarget',name:'Commanded',c:'cmd',dash:[7,5],f:deg},{k:'tilt',name:'Measured',c:'tilt',w:3,f:deg}],
  range:()=>{const a=[...vals('tilt'),...vals('tiltTarget')];return [Math.min(0,...a),Math.max(20,...a)*1.05]},ticks:4,gap:true},
 {title:'Acceleration · g',cls:'mid',show:()=>seen.acc,series:[{k:'ax',name:'X',c:'ax',w:3,f:a},{k:'ay',name:'Y',c:'ay',w:3,f:a},{k:'az',name:'Z',c:'az',w:3,f:a}],
  scale:()=>{const v=[...vals('ax'),...vals('ay'),...vals('az')],b=x=>Math.floor(x/.5+.16)*.5;return [Math.min(-.5,b(Math.min(...v))),Math.max(1,-b(-Math.max(...v))),.5]},tick:tk},
 {title:'Motion · total acceleration minus 1 g',cls:'small',show:()=>seen.acc,series:[{k:'mot',name:'Now',c:'mot',w:2,area:true,f:a},{k:'mot',name:'Peak',c:'mot',f:a,val:()=>Math.max(...vals('mot'))}],
  scale:()=>{const hi=nice(Math.max(.2,...vals('mot')));return [0,hi,hi]},tick:tk},
 {title:'Arm · °',cls:'small',show:()=>!seen.acc&&!seen.tilt,series:[{k:'angle',name:'Angle',c:'arm',w:2,f:deg}],range:()=>[0,Math.max(45,...vals('angle'))*1.1],ticks:2},
 {title:'Pads · raw',cls:'small',show:()=>seen.pads,series:[{k:'fsr_l',name:'L',c:'padl',w:2,f:v=>v??'—'},{k:'fsr_r',name:'R',c:'padr',w:2,f:v=>v??'—'}],range:()=>[0,4095],ticks:2,fixed:true}
];
plots.forEach(pl=>{
 const box=pl.box=document.createElement('article');box.className=pl.cls||'';
 box.innerHTML='<div><b data-t>'+pl.title+'</b><span></span></div><div class="plot"><canvas></canvas></div>';
 el('charts').insertBefore(box,el('charts').lastElementChild);
 pl.canvas=box.querySelector('canvas');pl.value=box.querySelector('span');
});
const translations={
 'Lift lab • Live monitor':['ห้องทดลองยก • ติดตามสด','抬升實驗室 • 即時監測'],
 'WebSocket address':['ที่อยู่ WebSocket','WebSocket 位址'],
 'Known grams':['น้ำหนักอ้างอิง (กรัม)','已知重量（公克）'],
 'Limit grams':['ขีดจำกัด (กรัม)','上限（公克）'],
 'Setup · limit and calibration':['ตั้งค่า · ขีดจำกัดและการสอบเทียบ','設定 · 上限與校正'],
 'Use at IDLE. Unload the saddle, tare, wait two seconds, then add the known mass. CAL requires USB.':[
 'ทำเมื่อหยุดนิ่ง (IDLE) นำน้ำหนักออกจากแท่น ตั้งศูนย์ รอสองวินาที แล้ววางน้ำหนักอ้างอิง ต้องใช้ USB สำหรับ CAL',
 '請在待機（IDLE）時操作。先清空托座並歸零，等兩秒，再放上已知重量的砝碼。CAL 需透過 USB。'],
 Tare:['ตั้งศูนย์','歸零'],'Calibrate g':['สอบเทียบ (g)','校正（g）'],'Set limit g':['ตั้งขีดจำกัด (g)','設定上限（g）'],
 'Last 15 seconds · newest at right':['15 วินาทีล่าสุด · ข้อมูลใหม่อยู่ขวา','最近 15 秒 · 右側為最新資料'],
 Disconnect:['ตัดการเชื่อมต่อ','中斷連線'],Disconnected:['ไม่ได้เชื่อมต่อ','未連線'],
 'Connecting…':['กำลังเชื่อมต่อ…','連線中…'],'Link closed · reconnect':['การเชื่อมต่อปิดแล้ว · เชื่อมต่อใหม่','連線已關閉 · 請重新連線'],
 'Telemetry stale':['ข้อมูลขาดช่วง','資料逾時'],'Force unavailable':['ไม่มีข้อมูลแรง','無施力資料'],'wrong hold':['จับผิดตำแหน่ง','施力位置錯誤'],
 UP:['ยกขึ้น','上升'],STOP:['หยุด','停止'],DOWN:['ลดลง','下降'],
 OFFLINE:['ออฟไลน์','離線'],IDLE:['พร้อม','待機'],RAISING:['กำลังยก','上升中'],LOWERING:['กำลังลด','下降中'],
 HOLD:['ค้างไว้','保持位置'],LIMIT_STOP:['เกินขีดจำกัด','超限停止'],ESTOP:['หยุดฉุกเฉิน','緊急停止'],
 'Force · g':['แรง · g','施力 · g'],'Pads · raw':['แผ่นกด · ค่าดิบ','壓力感測片 · 原始值'],'Arm · °':['แขนยก · °','抬臂角度 · °'],
 Live:['ปัจจุบัน','即時'],Limit:['ขีดจำกัด','上限'],L:['ซ้าย','左'],R:['ขวา','右'],Angle:['มุม','角度']
};
const NAMES={STOP:'STOPPED',LIMIT_STOP:'LIMIT STOP',ESTOP:'EMERGENCY STOP'};
const KIND={LIFTING:'go',RAISING:'go',LOWERING:'go',PAUSED:'pause',STOP:'halt',LIMIT_STOP:'halt',ESTOP:'halt'};
const CAUSE={
 force:['Stopped: force over limit',e=>'Force reached '+g(e.force)+'. The limit is '+g(e.limit)+'.','Force'],
 tilt:['Stopped: flap not where commanded',e=>'Flap measured '+deg(e.tilt)+', commanded '+deg(e.target)+'.','Tilt'],
 command:['Stopped on command',()=>'','Stop'],
 estop:['Stopped: emergency switch open',()=>'Close the switch, then send RESET over USB.','Emergency stop'],
 pause:['Paused',()=>'The flap holds its position.','Pause']
};
const HINT={STOP:'Press DOWN to lower.',PAUSED:'Press UP to continue or DOWN to lower.'};
const language=el('language');
try{language.value=localStorage.getItem('lift-language')||'en'}catch{}
function tr(key){return translations[key]?.[language.selectedIndex-1]??key}
const labels=[...document.querySelectorAll('[data-t]')].map(node=>[node,node.textContent]);
const aria=[...document.querySelectorAll('input[aria-label]')].map(node=>[node,node.getAttribute('aria-label')]);
let linkText='Disconnected';
function status(s){linkText=s;el('link').textContent=tr(s)}
function fit(n){n.style.fontSize='';let s=parseFloat(getComputedStyle(n).fontSize);while(n.scrollWidth>n.clientWidth&&s>22)n.style.fontSize=(s-=2)+'px'}
function display(p){
 const s=p?.state??'OFFLINE';
 el('state').textContent=language.selectedIndex?tr(s):NAMES[s]??s;fit(el('state'));
 el('panel').dataset.kind=p?KIND[s]||'rest':'off';
 el('warn').textContent=p?[p.force_g==null?tr('Force unavailable'):'',Math.max(p.fsr_l,p.fsr_r)>1700?tr('wrong hold'):''].filter(Boolean).join(' · '):'';
 const c=p&&cause&&CAUSE[cause.kind];el('cause').hidden=!c;
 if(c){el('causeTitle').textContent=tr(c[0]);el('causeText').textContent=c[1](cause);el('hint').textContent=tr(HINT[s]||'')}
 el('limitNow').textContent=p?tr('Limit')+' '+g(p.limit_g):'';
 el('tiltRow').hidden=!seen.tilt;
 el('tiltNow').textContent=deg(p?.tilt);el('targetNow').textContent=tr('Commanded')+' '+deg(p?.tiltTarget);
}
function localize(){
 document.documentElement.lang=language.value;
 for(const [node,key] of labels)node.textContent=tr(key);
 for(const [node,key] of aria)node.setAttribute('aria-label',tr(key));
 status(linkText);
 display(last===-Infinity?null:data.at(-1));
}
language.onchange=()=>{localize();try{localStorage.setItem('lift-language',language.value)}catch{}};
localize();

function offline(){
 last=-Infinity;buttons.forEach(b=>b.disabled=true);
 display(null);meter(null);el('grams').textContent='— g';el('grams').removeAttribute('data-over');el('warn').textContent='';
}
function reset(){data=[];events=[];cause=null;seen={}}
function causeOf(p,prev){
 const src=prev&&p.time-prev.time<300?prev:p, f=data.filter(q=>p.time-q.time<=600).map(q=>q.force_g).filter(fin);
 return {time:p.time,kind:CAUSE[p.reason]?p.reason:{LIMIT_STOP:'force',ESTOP:'estop',PAUSED:'pause'}[p.state]||'command',
  force:f.length?Math.max(...f):p.force_g,limit:p.limit_g,tilt:src.tilt??p.tilt,target:src.tiltTarget??p.tiltTarget};
}
function frame(line){
 if(line.startsWith('#')){status(line);return}
 let p;try{p=JSON.parse(line)}catch{return}
 if(!p||typeof p.state!=='string'||!Number.isFinite(p.limit_g))return;
 last=performance.now();p.time=last;
 const prev=data.at(-1);data.push(p);
 if(data.length>400)data.shift();
 if(fin(p.tilt))seen.tilt=true;p.mot=[p.ax,p.ay,p.az].every(fin)?Math.abs(Math.hypot(p.ax,p.ay,p.az)-1):null;if(fin(p.mot))seen.acc=true;if(p.fsr_l>0||p.fsr_r>0)seen.pads=true;
 const k=KIND[p.state];
 if(k!=='halt'&&k!=='pause')cause=null;
 else if(!cause||prev?.state!==p.state){
  cause=causeOf(p,prev);if(prev&&prev.state!==p.state)events.push(cause);
 }
 buttons.forEach(b=>b.disabled=false);
 display(p);meter(p);el('grams').textContent=g(p.force_g);
 el('grams').toggleAttribute('data-over',Math.abs(p.force_g)>=p.limit_g);
}
async function send(s){
 if(socket?.readyState===1)socket.send(s);
 else if(writer)await writer.write(new TextEncoder().encode(s+'\n'));
}
buttons.forEach((b,i)=>b.onclick=()=>send(['UP','STOP','DOWN'][i]).catch(e=>status(e.message)));
function setupCommand(cmd,id){
 if(last===-Infinity)return;
 if(!id || el(id).checkValidity() && el(id).value)send(cmd+(id?' '+el(id).value:'')).catch(e=>status(e.message));
 else el(id).reportValidity();
}
el('cal').onclick=()=>setupCommand('CAL','known');
el('tare').onclick=()=>setupCommand('TARE');
el('apply').onclick=()=>setupCommand('LIMIT','limit');
async function closeLink(){
 el('cal').disabled=true;
 epoch++;offline();
 const r=reader,w=writer,p=port;
 socket?.close();socket=reader=writer=port=null;
 if(r)await r.cancel().catch(()=>{});
 if(w)w.releaseLock();
 if(p)await p.close().catch(()=>{});
 status('Disconnected');
}
el('close').onclick=closeLink;
el('wifi').onclick=async()=>{
 await closeLink();const id=epoch;reset();
 try{
  const s=socket=new WebSocket(el('url').value);status('Connecting…');
  s.onopen=()=>{if(id===epoch)status('Wi-Fi · WebSocket')};
  s.onmessage=e=>{if(id===epoch)e.data.split('\n').forEach(frame)};
  s.onclose=()=>{if(id===epoch){offline();status('Link closed · reconnect')}};
 }catch(e){status(e.message)}
};
el('serial').disabled=!navigator.serial;
el('serial').onclick=async()=>{
 await closeLink();const id=epoch;reset();
 try{
  const p=await navigator.serial.requestPort();
  if(id!==epoch)return;
  await p.open({baudRate:115200});
  if(id!==epoch){await p.close();return}
  port=p;writer=p.writable.getWriter();const r=reader=p.readable.getReader();
  el('cal').disabled=false;status('USB · 115200');let buf='';const decoder=new TextDecoder();
  try{while(id===epoch){
   const {value,done}=await r.read();if(done||id!==epoch)break;
   buf+=decoder.decode(value,{stream:true});let lines=buf.split('\n');buf=lines.pop();lines.forEach(frame);
  }}finally{r.releaseLock();if(id===epoch){reader=null;await closeLink()}}
 }catch(e){if(id===epoch){await closeLink();status(e.message)}}
};

const GUT=46,SPAN=15000,nice=x=>{const p=10**Math.floor(Math.log10(x)),m=x/p;return p*[1,1.2,1.5,2,2.5,3,4,5,6,8,10].find(n=>n>=m-1e-9)};
function surface(cv){
 const w=cv.clientWidth,h=cv.clientHeight,d=devicePixelRatio||1;
 cv.width=Math.round(w*d);cv.height=Math.round(h*d);const c=cv.getContext('2d');c.scale(d,d);
 c.font='600 13px system-ui,sans-serif';c.textBaseline='middle';return [c,w,h];
}
function paint(pl,first,now,col){
 const [c,w,h]=surface(pl.canvas);if(!w||!h)return;
 const X=t=>GUT+(w-GUT-4)*(1-(now-t)/SPAN), top=first&&events.length?30:8, bot=h-6;
 let lo,hi,st;if(pl.scale)[lo,hi,st]=pl.scale();else{const [l0,h0]=pl.range();st=pl.fixed?(h0-l0)/(pl.ticks-1):nice((h0-l0)/(pl.ticks-1));lo=Math.floor((l0>-st*.15?Math.max(l0,0):l0)/st)*st;hi=Math.ceil(h0/st)*st}
 const Y=v=>bot-(v-lo)/(hi-lo)*(bot-top);
 c.textAlign='right';
 for(let v=lo;v<=hi+st/2;v+=st){c.fillStyle=col('mu');c.fillText(pl.tick?pl.tick(v):Math.round(v),GUT-8,Y(v));
  c.fillStyle=col('grid');c.fillRect(GUT,Math.round(Y(v)),w-GUT,1);
 }
 for(let s=5;s<15;s+=5)c.fillRect(Math.round(X(now-s*1000)),top,1,bot-top);
 const segs=keys=>{const out=[];let cur,prev=-Infinity;
  for(const p of data){if(!keys.every(k=>fin(p[k]))){cur=null;continue}
   if(!cur||p.time-prev>400)out.push(cur=[]);cur.push([X(p.time),...keys.map(k=>Y(p[k]))]);prev=p.time}
  return out};
 c.save();c.beginPath();c.rect(GUT,0,w-GUT,h);c.clip();c.lineJoin='round';
 if(pl.gap){c.fillStyle=col('tilt');c.globalAlpha=.2;
  for(const s of segs(['tiltTarget','tilt'])){c.beginPath();s.forEach(([x,a])=>c.lineTo(x,a));for(let i=s.length;i--;)c.lineTo(s[i][0],s[i][2]);c.fill()}
  c.globalAlpha=1}
 const stroke=(sr,color)=>{c.strokeStyle=color;c.lineWidth=sr.w||2;c.setLineDash(sr.dash||[]);c.beginPath();
  for(const s of segs([sr.k]))s.forEach(([x,y],i)=>i?c.lineTo(x,y):c.moveTo(x,y));c.stroke()};
 pl.series.forEach((sr,j)=>{
  if(sr.area){c.fillStyle=col(sr.c);c.globalAlpha=.22;
   for(const s of segs([sr.k])){c.beginPath();c.moveTo(s[0][0],bot);s.forEach(([x,y])=>c.lineTo(x,y));c.lineTo(s.at(-1)[0],bot);c.fill()}c.globalAlpha=1}
  if(!sr.val)stroke(sr,col(sr.c));
  if(pl.over&&!j&&data.length){c.save();c.beginPath();c.rect(GUT,0,w,Y(data.at(-1).limit_g));c.clip();stroke(sr,col('limit'));c.restore()}
 });
 c.restore();c.setLineDash([]);
 let edge=-Infinity;
 for(const e of events){
  const x=X(e.time);if(x<GUT)continue;const kc=col(e.kind==='pause'?'pause':'halt');
  c.fillStyle=kc;c.fillRect(Math.round(x)-1,first?top-6:top,2,bot-(first?top-6:top));
  if(!first)continue;
  c.font='700 14px system-ui,sans-serif';const t=tr(CAUSE[e.kind][2]),tw=c.measureText(t).width+16,left=x+tw>w?x-tw:x;
  if(left<edge+4)continue;edge=left+tw;
  c.beginPath();c.roundRect(left,1,tw,22,6);c.fill();c.fillStyle=col('onhalt');c.textAlign='left';c.fillText(t,left+8,12.5);
 }
}
function meter(p){
 const f=p?.force_g,L=p?.limit_g,on=L>0,ok=on&&fin(f),z=ok?f>=L?'over':f>=NEAR*L?'near':'':'none',m=el('meter');
 m.dataset.zone=z;el('pct').textContent=ok?String(Math.round(f/L*100)).replace('-','−')+'%':'—';fit(el('pct'));
 on?m.setAttribute('aria-valuemax',L):m.removeAttribute('aria-valuemax');
 ok?m.setAttribute('aria-valuenow',f):m.removeAttribute('aria-valuenow');
 const [c,w,h]=surface(el('bar'));if(!w||!h)return;
 const css=getComputedStyle(document.documentElement),col=n=>css.getPropertyValue('--'+n).trim();
 // Vertical column on wide screens, horizontal bar when the box is wider than tall. a,b: distance from the zero end.
 const up=h>w,B=up?48:30,len=up?h-2:w,P=v=>Math.max(0,Math.min(1,v/(TOP*L)))*len,box=(a,b,t=B)=>up?[0,h-1-b,t,b-a]:[a,0,b-a,t];
 c.beginPath();c.roundRect(...box(0,len),6);c.fillStyle=col('grid');c.fill();
 if(!on)return;
 c.save();c.clip();c.globalAlpha=.3;
 c.fillStyle=col('pause');c.fillRect(...box(P(NEAR*L),P(L)));c.fillStyle=col('limit');c.fillRect(...box(P(L),len));c.globalAlpha=1;
 if(ok&&f>0){c.fillStyle=col(z==='over'?'limit':z?'pause':'force');c.fillRect(...box(0,P(f)))}
 c.restore();
 for(const [v,name,k] of [[NEAR*L,'Near limit','pause'],[L,'Limit','limit']]){
  const d=P(v);c.fillStyle=col('card');c.fillRect(...box(d-3,d+3));c.fillStyle=col(k);c.fillRect(...box(d-1.5,d+1.5,B+8));
  const x=up?B+10:d+(k==='pause'?-4:4),y=up?h-1-d:B+14;c.textAlign=up||k==='limit'?'left':'right';
  c.font='700 15px system-ui,sans-serif';c.fillText(tr(name),x,y-(up?10:0));
  c.font='600 13px system-ui,sans-serif';c.fillStyle=col('mu');c.fillText(g(v),x,y+(up?9:17));
 }
}
setInterval(()=>{
 meter(last===-Infinity?null:data.at(-1));
 const now=performance.now();
 if(last!==-Infinity&&now-last>750){offline();status('Telemetry stale')}
 while(data.length&&now-data[0].time>SPAN)data.shift();
 while(events.length&&now-events[0].time>SPAN)events.shift();
 el('link').toggleAttribute('data-on',last!==-Infinity);
 const css=getComputedStyle(document.documentElement),col=n=>css.getPropertyValue('--'+n).trim();
 const vis=plots.filter(pl=>(pl.box.hidden=pl.show?!pl.show():false,!pl.box.hidden));
 vis.forEach((pl,i)=>{
  paint(pl,!i,now,col);
  pl.value.replaceChildren(...pl.series.map(sr=>{const s=document.createElement('i');s.style.color=col(sr.c);
   s.textContent=tr(sr.name)+' '+(last===-Infinity?'—':sr.f(sr.val?sr.val():data.at(-1)?.[sr.k]));return s}));
 });
 const [c,w]=surface(el('axis'));c.fillStyle=col('mu');
 for(let s=0;s<=15;s+=5){const x=GUT+(w-GUT-4)*(1-s/15);c.textAlign=s?s==15?'left':'center':'right';c.fillText(s?'−'+s+' s':tr('now'),x,10)}
},80);
</script></html>
)lift";
