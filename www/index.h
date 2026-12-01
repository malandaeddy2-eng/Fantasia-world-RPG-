<!DOCTYPE html>
<html lang="fr"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><title>Fantasia World</title>
<style>html,body{margin:0;height:100%;background:#120a36;color:#ffe9a8;font:600 16px system-ui,sans-serif}#m{position:fixed;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center;text-align:center;padding:24px;gap:12px}#e{font:13px system-ui;color:#ffb0b0;max-width:440px;line-height:1.4}button{font:700 16px system-ui;padding:10px 26px;border-radius:22px;border:2px solid #ffe27a;background:#ffd34a;color:#3a1850;display:none}</style></head>
<body><div id="m"><div style="font-size:22px">✨ Fantasia World</div><div id="t">Recherche de mises à jour…</div><div id="e"></div><button id="b">Continuer</button></div>
<script>
// Lanceur v3 : interroge l'API GitHub (trouve tout seul la bonne branche et le bon fichier), compare la version, télécharge avec progression et explique les erreurs.
const OWN='malandaeddy2-eng',REPO='Fantasia-world',API='https://api.github.com/repos/'+OWN+'/'+REPO+'/contents/';
const RAW=['main','master','principal'].map(b=>'https://raw.githubusercontent.com/'+OWN+'/'+REPO+'/'+b+'/www/game.html').concat(['https://cdn.jsdelivr.net/gh/'+OWN+'/'+REPO+'@main/www/game.html']);
const CK='fw-game-v1',$=id=>document.getElementById(id),say=t=>$('t').textContent=t,errs=[];
const vOf=h=>{const m=h.match(/fw-version" content="([^"]+)"/);return m?m[1]:null};
async function download(u){const r=await fetch(u+(u.includes('?')?'&':'?')+'t='+Date.now(),{cache:'no-store'});if(!r.ok)throw new Error('HTTP '+r.status+' ('+u.split('/')[2]+')');const tot=+r.headers.get('content-length')||0,rd=r.body.getReader(),ch=[];let n=0;
 for(;;){const{done,value}=await rd.read();if(done)break;ch.push(value);n+=value.length;say('Téléchargement de la mise à jour… '+(n/1048576).toFixed(1)+(tot?' / '+(tot/1048576).toFixed(1):'')+' Mo')}
 const h=new TextDecoder().decode(await new Blob(ch).arrayBuffer());if(h.length<1500000||!h.includes('</html>'))throw new Error('fichier incomplet ('+Math.round(h.length/1024)+' Ko)');return h}
async function findRemote(){for(const path of ['www','']){const r=await fetch(API+path+'?t='+Date.now(),{cache:'no-store',headers:{Accept:'application/vnd.github+json'}});
  if(r.status===404){errs.push('GitHub ne trouve pas '+(path?'le dossier « www »':'le dépôt')+' ('+OWN+'/'+REPO+') : dépôt privé ou nom incorrect');continue}
  if(r.status===403){errs.push('GitHub limite temporairement les requêtes, réessaie dans quelques minutes');return null}
  if(!r.ok){errs.push('API GitHub : HTTP '+r.status);continue}
  const j=await r.json(),f=j.find(x=>x.name.toLowerCase()==='game.html');if(f)return{sha:f.sha,url:f.download_url};
  errs.push('game.html est absent du dossier '+(path||'racine')+' (fichiers vus : '+j.map(x=>x.name).slice(0,6).join(', ')+')')}return null}
async function start(){let html=null,cached=null,good=false;
 try{const c=await caches.open(CK),r=await c.match('game');if(r)cached=await r.text()}catch(e){}
 if(navigator.onLine===false)errs.push('Pas de connexion internet');
 else{
  try{const rem=await findRemote();if(rem){if(cached&&rem.sha===localStorage.getItem('fw_sha')){say('Jeu à jour ✓');html=cached;good=true}
    else{const h=await download(rem.url);html=h;try{const c=await caches.open(CK);await c.put('game',new Response(h));localStorage.setItem('fw_sha',rem.sha)}catch(e){}say('Mise à jour installée ✓ '+(vOf(h)||''));good=true}}}catch(e){errs.push('Réseau : '+String(e&&e.message||e))}
  if(!good)for(const u of RAW){try{const h=await download(u);html=h;try{const c=await caches.open(CK);await c.put('game',new Response(h))}catch(e){}say('Mise à jour installée ✓ '+(vOf(h)||''));good=true;break}catch(e){errs.push(String(e&&e.message||e))}}}
 if(!html)html=cached;
 if(!html){try{const r=await fetch('game.html');if(r.ok)html=await r.text();else errs.push('game.html est absent de l\'application elle-même (HTTP '+r.status+') : reconstruis l\'APK')}catch(e){errs.push('lecture de game.html impossible')}}
 if(!good||!html){if(errs.length)$('e').textContent='⚠️ Mise à jour impossible :\n'+[...new Set(errs)].slice(0,4).join('\n');$('e').style.whiteSpace='pre-line';$('b').textContent=html?'Continuer':'Réessayer';$('b').style.display='block';await new Promise(res=>{$('b').onclick=res;if(html)setTimeout(res,9000)})}
 if(!html){location.reload();return}
 document.open();document.write(html);document.close()}
start();
</script></body></html>
  
