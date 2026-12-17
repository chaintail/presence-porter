const char PAGE[] PROGMEM=R"lift(
<!doctype html>
<html lang="en"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Lift lab • Live monitor</title>
<style>
*{box-sizing:border-box}body{background:#10181e;color:#edf6f4;font:16px system-ui;margin:0 auto;padding:16px;max-width:940px;font-variant-numeric:tabular-nums}
header,nav,section,footer{display:flex;align-items:center;gap:8px;flex-wrap:wrap}header,section{justify-content:space-between}
h1{font-size:18px;letter-spacing:.12em}small,label,footer{color:#adbfc9}
button,input{font:inherit;padding:12px;border:1px solid #40535e;border-radius:9px;background:#1d3039;color:inherit;min-width:0}
button{cursor:pointer;font-weight:650;touch-action:manipulation}button:disabled{opacity:.45}input{width:12em;flex:1}button:active{filter:brightness(1.5)}
section{padding:18px 0 10px}strong{font-size:clamp(25px,6vw,52px);letter-spacing:-.04em}#grams{color:#59e5bc}
nav button{flex:1;padding:18px 0;font-size:20px}#stop{background:#ff7464;color:#171e24}#warn{color:#ffc166;min-height:24px}
article{margin:12px 0;background:#19252d;border-radius:12px;padding:12px}canvas{width:100%;height:115px;display:block}
footer{font-size:13px;justify-content:space-between}#link{max-width:65%;text-align:right;overflow-wrap:anywhere}
select{font:inherit;color:inherit;background:#1d3039;border:1px solid #40535e;border-radius:8px;padding:6px}
#link{overflow-wrap:anywhere} #keys button{min-width:0}
</style>
<header><h1>LIFT / 01</h1><select id="language" aria-label="Language / ภาษา / 語言"><option value="en">English</option><option value="th">ไทย</option><option value="zh-TW">繁體中文</option></select><small id="link" role="status">Disconnected</small></header>
<nav style="flex-wrap:nowrap"><input aria-label="WebSocket address" id="url" value="ws://192.168.4.1:81/"><button style="flex:none;font-size:15px;padding:12px" id="wifi">Wi-Fi</button><button style="flex:none;font-size:15px;padding:12px" id="serial">USB</button></nav>
<section><strong id="state">OFFLINE</strong><strong id="grams">— g</strong></section>
<div id="warn"></div>
<nav id="keys"><button disabled>UP</button><button disabled id="stop">STOP</button><button disabled>DOWN</button></nav>
<details style="margin-top:16px"><summary>Setup · limit and calibration</summary>
<p>Use at IDLE. Unload the saddle, tare, wait two seconds, then add the known mass. CAL requires USB.</p>
<p><button id="tare">Tare</button> <input style="width:6em" type="number" id="known" aria-label="Known grams" min="1" max="5000" value="500"> <button id="cal" disabled>Calibrate g</button></p>
<p><input type="number" style="width:6em" id="limit" min="1" max="5000" aria-label="Limit grams" value="1200"> <button id="apply">Set limit g</button></p>
</details>
<main></main>
<footer><span>Last 15 seconds · newest at right</span><button id="close">Disconnect</button></footer>
<script>
'use strict';
const el=id=>document.getElementById(id), buttons=[...document.querySelectorAll('#keys button')];
const plots=[
 ['Force · g',['force_g','limit_g'],['#59e5bc','#ff8b79']],
 ['Pads · raw',['fsr_l','fsr_r'],['#ffc166','#bca6ff']],
 ['Arm · °',['angle'],['#66bfff']]
].map(([title,keys,colors])=>{
 const box=document.createElement('article');
 box.innerHTML='<footer><b>'+title+'</b><span></span></footer><canvas></canvas>';
 document.querySelector('main').append(box);
 return {keys,colors,canvas:box.querySelector('canvas'),value:box.querySelector('span')};
});
let socket,port,reader,writer,last=-Infinity,data=[],epoch=0;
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
const language=el('language');
try{language.value=localStorage.getItem('lift-language')||'en'}catch{}
function tr(key){return translations[key]?.[language.selectedIndex-1]??key}
const labels=[...document.querySelectorAll('title,summary,details p:first-of-type,button,main b,body>footer span')].map(node=>[node,node.textContent]);
const aria=[...document.querySelectorAll('input[aria-label]')].map(node=>[node,node.getAttribute('aria-label')]);
let linkText='Disconnected';
function status(s){linkText=s;el('link').textContent=tr(s)}
function display(p){
 el('state').textContent=tr(p?.state??'OFFLINE');
 el('warn').textContent=p?[p.force_g==null?tr('Force unavailable'):'',Math.max(p.fsr_l,p.fsr_r)>1700?tr('wrong hold'):''].filter(Boolean).join(' · '):'';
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
 display(null);el('grams').textContent='— g';el('warn').textContent='';
}
function frame(line){
 if(line.startsWith('#')){status(line);return}
 let p;try{p=JSON.parse(line)}catch{return}
 if(!p||typeof p.state!=='string'||!Number.isFinite(p.limit_g))return;
 last=performance.now();p.time=last;data.push(p);
 if(data.length>400)data.shift();
 buttons.forEach(b=>b.disabled=false);
 display(p);el('grams').textContent=(p.force_g??'—')+' g';
 el('grams').style.color=Math.abs(p.force_g)>=p.limit_g?'#ff7464':'#59e5bc';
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
 await closeLink();const id=epoch;data=[];
 try{
  const s=socket=new WebSocket(el('url').value);status('Connecting…');
  s.onopen=()=>{if(id===epoch)status('Wi-Fi · WebSocket')};
  s.onmessage=e=>{if(id===epoch)e.data.split('\n').forEach(frame)};
  s.onclose=()=>{if(id===epoch){offline();status('Link closed · reconnect')}};
 }catch(e){status(e.message)}
};
el('serial').disabled=!navigator.serial;
el('serial').onclick=async()=>{
 await closeLink();const id=epoch;data=[];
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
setInterval(()=>{
 const now=performance.now();
 if(last!==-Infinity&&now-last>750){offline();status('Telemetry stale')}
 while(data.length&&now-data[0].time>15000)data.shift();
 plots.forEach(({canvas,value,keys,colors},index)=>{
  const w=canvas.clientWidth,h=canvas.clientHeight,d=devicePixelRatio||1;
  canvas.width=w*d;canvas.height=h*d;const c=canvas.getContext('2d');c.scale(d,d);
  const lo=index?0:Math.min(0,...data.map(p=>p.force_g??0));
  const hi=[Math.max(100,...data.map(p=>Math.max(p.force_g??0,p.limit_g)))*1.1,4095,45][index];
  const y=v=>h-9-(v-lo)/(hi-lo)*(h-20);
  c.font='11px system-ui';
  for(let i=0;i<=2;i++){
   const v=lo+(hi-lo)*i/2;c.fillStyle='#92a7b4';c.fillText(Math.round(v),0,y(v)+4);
   c.fillStyle='#31434e';c.fillRect(40,y(v),w-40,1);
  }
  value.replaceChildren();
  keys.forEach((k,j)=>{
   const span=document.createElement('span');span.style.color=colors[j];
   span.textContent=' '+tr([['Live','Limit'],['L','R'],['Angle']][index][j])+' '+(last===-Infinity?'—':data.at(-1)?.[k]??'—');value.append(span);
   c.strokeStyle=colors[j];c.lineWidth=2;c.setLineDash(k==='limit_g'?[6,4]:[]);c.beginPath();
   let prev=-Infinity;
   for(const p of data){
    if(p[k]==null){prev=-Infinity;continue}
    const x=w-(now-p.time)/15000*(w-40);
    if(p.time-prev>400)c.moveTo(x,y(p[k]));else c.lineTo(x,y(p[k]));prev=p.time;
   }c.stroke();
  });
 });
},80);
</script></html>
)lift";
