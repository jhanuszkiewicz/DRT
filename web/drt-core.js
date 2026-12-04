// DRT core: kostka (konwencje Kociemby), DR, EO→DR, triggery. Bez DOM — działa też w node.
// ===== DR core (konwencje Kociemby, jak w DRT/src/cubie.hpp) =====
const FACES = "URFDLB";
const MOVE_DEF = {
  U:{cp:[3,0,1,2,4,5,6,7],co:[0,0,0,0,0,0,0,0],ep:[3,0,1,2,4,5,6,7,8,9,10,11],eo:[0,0,0,0,0,0,0,0,0,0,0,0]},
  R:{cp:[4,1,2,0,7,5,6,3],co:[2,0,0,1,1,0,0,2],ep:[8,1,2,3,11,5,6,7,4,9,10,0],eo:[0,0,0,0,0,0,0,0,0,0,0,0]},
  F:{cp:[1,5,2,3,0,4,6,7],co:[1,2,0,0,2,1,0,0],ep:[0,9,2,3,4,8,6,7,1,5,10,11],eo:[0,1,0,0,0,1,0,0,1,1,0,0]},
  D:{cp:[0,1,2,3,5,6,7,4],co:[0,0,0,0,0,0,0,0],ep:[0,1,2,3,5,6,7,4,8,9,10,11],eo:[0,0,0,0,0,0,0,0,0,0,0,0]},
  L:{cp:[0,2,6,3,4,1,5,7],co:[0,1,2,0,0,2,1,0],ep:[0,1,10,3,4,5,9,7,8,2,6,11],eo:[0,0,0,0,0,0,0,0,0,0,0,0]},
  B:{cp:[0,1,3,7,4,5,2,6],co:[0,0,1,2,0,0,2,1],ep:[0,1,2,11,4,5,6,10,8,9,3,7],eo:[0,0,0,1,0,0,0,1,0,0,1,1]},
};
function solved(){return{cp:[0,1,2,3,4,5,6,7],co:[0,0,0,0,0,0,0,0],ep:[0,1,2,3,4,5,6,7,8,9,10,11],eo:[0,0,0,0,0,0,0,0,0,0,0,0]};}
function mul(a,b){const r={cp:[],co:[],ep:[],eo:[]};
  for(let i=0;i<8;i++){r.cp[i]=a.cp[b.cp[i]];r.co[i]=(a.co[b.cp[i]]+b.co[i])%3;}
  for(let i=0;i<12;i++){r.ep[i]=a.ep[b.ep[i]];r.eo[i]=(a.eo[b.ep[i]]+b.eo[i])%2;}return r;}
function inv(a){const r={cp:[],co:[],ep:[],eo:[]};
  for(let i=0;i<8;i++){r.cp[a.cp[i]]=i;}for(let i=0;i<8;i++){r.co[i]=(3-a.co[r.cp[i]])%3;}
  for(let i=0;i<12;i++){r.ep[a.ep[i]]=i;}for(let i=0;i<12;i++){r.eo[i]=a.eo[r.ep[i]];}return r;}
// ruch HTM: m = 3*face + (pow-1)
const MOVES=[];for(let f=0;f<6;f++){let c=solved();for(let p=0;p<3;p++){c=mul(c,MOVE_DEF[FACES[f]]);MOVES.push(c);}}
const SUF=["","2","'"];
const moveName=m=>FACES[(m/3)|0]+SUF[m%3];
const invMove=m=>3*((m/3)|0)+(2-m%3);
function parseMoves(s){ // zwraca {normal:[], inverse:[]} ; nawiasy = NISS
  s=s.replace(/\/\/[^\n]*/g," ").replace(/[’`´]/g,"'");
  const res={normal:[],inverse:[]};let inParen=false;
  const re=/\(|\)|([URFDLB])(2'|'2|2|'|3)?|(\S)/g;let t;
  while((t=re.exec(s))){
    if(t[0]==="("){if(inParen)throw new Error("zagnieżdżony nawias");inParen=true;continue;}
    if(t[0]===")"){if(!inParen)throw new Error("nadmiarowy ')'");inParen=false;continue;}
    if(t[3]!==undefined){if(/[\s,.;]/.test(t[3]))continue;throw new Error("nieznany symbol: "+t[3]);}
    const f=FACES.indexOf(t[1]);const sfx=t[2]||"";
    const p=sfx===""?0:(sfx.includes("2")?1:2);
    (inParen?res.inverse:res.normal).push(3*f+p);
  }
  if(inParen)throw new Error("brak ')'");return res;}
function applySeq(c,seq){for(const m of seq)c=mul(c,MOVES[m]);return c;}
function invSeq(seq){return seq.slice().reverse().map(invMove);}
function fmt(seq){return seq.map(moveName).join(" ");}
function isSolved(c){const s=solved();return c.cp.every((v,i)=>v===s.cp[i]&&c.co[i]===0)&&c.ep.every((v,i)=>v===i&&c.eo[i]===0);}
function isDR(c){return c.co.every(x=>x===0)&&c.eo.every(x=>x===0)&&[8,9,10,11].every(i=>c.ep[i]>=8);}
// scalanie / skracanie sekwencji (cancel)
function simplify(seq){const out=[];for(const m of seq){
  const f=(m/3)|0;let j=out.length-1;
  // szukaj tej samej ściany przez komutujące (przeciwną) ścianę
  let k=j; if(k>=0 && ((out[k]/3)|0)!==f && ((out[k]/3)|0)%3===f%3) k--;
  if(k>=0 && ((out[k]/3)|0)===f){const p=((out[k]%3+1)+(m%3+1))%4; if(p===0)out.splice(k,1); else out[k]=3*f+p-1;}
  else out.push(m);}return out;}

// ===== współrzędne DR =====
const FACT=[1,1,2,6,24,120,720,5040,40320,362880,3628800,39916800,479001600];
function permIdx(a){const n=a.length;let r=0;for(let i=0;i<n;i++){let c=0;for(let j=i+1;j<n;j++)if(a[j]<a[i])c++;r+=c*FACT[n-1-i];}return r;}
function idxPerm(r,n){const avail=[...Array(n).keys()],a=[];for(let i=0;i<n;i++){const f=FACT[n-1-i];const c=Math.floor(r/f);r%=f;a.push(avail.splice(c,1)[0]);}return a;}
function parity(a){let p=0;for(let i=0;i<a.length;i++)for(let j=i+1;j<a.length;j++)if(a[j]<a[i])p^=1;return p;}
const DOM=[0,1,2, 9,10,11, 4, 7, 13, 16]; // U U2 U' D D2 D' R2 F2 L2 B2
const NDOM=DOM.length;
function toCoord(c){return{cp:permIdx(c.cp),ud:permIdx(c.ep.slice(0,8)),e:permIdx(c.ep.slice(8).map(x=>x-8))};}
function fromCoord(k){const cp=idxPerm(k.cp,8),ud=idxPerm(k.ud,8),e=idxPerm(k.e,4).map(x=>x+8);
  return{cp,co:Array(8).fill(0),ep:ud.concat(e),eo:Array(12).fill(0)};}

let T=null; // tablice
function buildTables(){
  const t0=Date.now();
  const mcp=new Uint16Array(40320*NDOM),mud=new Uint16Array(40320*NDOM),me=new Uint8Array(24*NDOM);
  for(let i=0;i<40320;i++){const p=idxPerm(i,8);
    for(let k=0;k<NDOM;k++){const M=MOVES[DOM[k]];
      mcp[i*NDOM+k]=permIdx(M.cp.map(x=>p[x]));
      mud[i*NDOM+k]=permIdx(M.ep.slice(0,8).map(x=>p[x]));}}
  for(let i=0;i<24;i++){const p=idxPerm(i,4);for(let k=0;k<NDOM;k++){const M=MOVES[DOM[k]];me[i*NDOM+k]=permIdx(M.ep.slice(8).map(x=>p[x-8]));}}
  // BFS: wielo-źródłowy, po (x*24+e)
  function bfs(mx,sources){const N=40320*24,d=new Uint8Array(N).fill(255);let fr=[];
    for(const s of sources){if(d[s]===255){d[s]=0;fr.push(s);}}let depth=0;
    while(fr.length){const nx=[];for(const s of fr){const x=(s/24)|0,e=s%24;
      for(let k=0;k<NDOM;k++){const t=mx[x*NDOM+k]*24+me[e*NDOM+k];if(d[t]===255){d[t]=depth+1;nx.push(t);}}}
      fr=nx;depth++;}return d;}
  const pcp=bfs(mcp,[0]),pud=bfs(mud,[0]);
  // grupa HTR (półobroty) — BFS z odległościami
  const HT=[1,10,4,13,7,16]; // U2 D2 R2 L2 F2 B2 jako indeksy w DOM? -> mapujemy na indeksy DOM
  const HTk=HT.map(m=>DOM.indexOf(m));
  const htr=new Map();const key=(a,b,c)=>(a*40320+b)*24+c;
  let fr=[[0,0,0]];htr.set(0,0);let depth=0;const hcpS=new Set(),hudeS=new Set(),hcpeS=new Set();
  while(fr.length){const nx=[];for(const [a,b,c] of fr){hcpeS.add(a*24+c);hudeS.add(b*24+c);
    for(const k of HTk){const a2=mcp[a*NDOM+k],b2=mud[b*NDOM+k],c2=me[c*NDOM+k];const kk=key(a2,b2,c2);
      if(!htr.has(kk)){htr.set(kk,depth+1);nx.push([a2,b2,c2]);}}}fr=nx;depth++;}
  const hcp=bfs(mcp,[...hcpeS]),hud=bfs(mud,[...hudeS]);
  T={mcp,mud,me,pcp,pud,htr,hcp,hud,key};
  return Date.now()-t0;}

// IDA* — generyczny; h(cp,ud,e), goal(cp,ud,e)
const AX=k=>{const f=(DOM[k]/3)|0;return f;};
function ida(start,hfn,goal,opts={}){
  const {mcp,mud,me}=T;const path=[];let nodes=0;const all=opts.all;const found=[];
  const maxLen=opts.maxLen??30;
  function dfs(cp,ud,e,g,bound,last){
    const h=hfn(cp,ud,e);if(g+h>bound)return false;
    if(g===bound){ if(goal(cp,ud,e)){ if(all){found.push(path.slice());if(found.length>=(opts.cap||500))return true;return false;} return true;} return false;}
    for(let k=0;k<NDOM;k++){const f=AX(k);
      if(last>=0){const lf=AX(last);if(f===lf)continue;if(f%3===lf%3&&f<lf)continue;}
      nodes++;path.push(k);
      if(dfs(mcp[cp*NDOM+k],mud[ud*NDOM+k],me[e*NDOM+k],g+1,bound,k))return true;
      path.pop();}
    return false;}
  for(let b=hfn(start.cp,start.ud,start.e);b<=maxLen;b++){
    if(dfs(start.cp,start.ud,start.e,0,b,-1)&&!all)return{len:b,sol:path.map(k=>DOM[k]),nodes};
    if(all&&found.length){return{len:b,sols:found.map(p=>p.map(k=>DOM[k])),nodes};}
  }return null;}
function solveDom(k){const {pcp,pud}=T;
  return ida(k,(c,u,e)=>Math.max(pcp[c*24+e],pud[u*24+e]),(c,u,e)=>c===0&&u===0&&e===0);}
function htrDist(k){const v=T.htr.get(T.key(k.cp,k.ud,k.e));return v===undefined?-1:v;}
function solveHTR(k,all){const {hcp,hud,htr,key}=T;
  return ida(k,(c,u,e)=>Math.max(hcp[c*24+e],hud[u*24+e]),(c,u,e)=>htr.has(key(c,u,e)),{all,cap:2000});}

// cechy
const TET=[0,1,0,1,1,0,1,0]; // tetrada rogu wg pozycji/sztuki
const ESL=[0,1,0,1,0,1,0,1]; // krawędzie U/D: 1 = należą do M (UF UB DF DB), 0 = do S (UR UL DR DL)
function features(c){let bc=0,be=0,es=0;
  for(let i=0;i<8;i++)if(TET[c.cp[i]]!==TET[i])bc++;
  for(let i=0;i<8;i++)if(ESL[c.ep[i]]!==ESL[i])be++;
  return{bc,be};}

function rnd(n){return Math.floor(Math.random()*n);}
function randomDR(){for(;;){const cp=rnd(40320),ud=rnd(40320),e=rnd(24);
  if(parity(idxPerm(cp,8))===(parity(idxPerm(ud,8))^parity(idxPerm(e,4))))return{cp,ud,e};}}
function randomDomSeq(n){const s=[];let last=-1;while(s.length<n){const k=rnd(NDOM);const f=AX(k);
  if(last>=0){const lf=AX(last);if(f===lf||(f%3===lf%3&&f<lf))continue;}s.push(DOM[k]);last=k;}return s;}
// scramble = sol(Y)^-1 + P, gdzie Y = X * P^-1 ; długość nie zdradza optimum
function makeScramble(X){const Xc=fromCoord(X);
  for(;;){const P=randomDomSeq(6+rnd(4));const Y=applySeq(Xc,invSeq(P));const r=solveDom(toCoord(Y));
    const s=simplify(invSeq(r.sol).concat(P));
    const chk=applySeq(solved(),s);if(JSON.stringify(toCoord(chk))!==JSON.stringify(X))throw new Error("scramble bug");
    return s;}}
// ===== wyliczanie wszystkich przejść DR->HTR o zadanej długości =====
// zwraca sekwencje długości `depth`, które kończą w HTR i nie przechodzą przez HTR wcześniej
function enumHTR(k,depth,cap){const {mcp,mud,me,hcp,hud,htr,key}=T;const out=[],path=[];
  function dfs(cp,ud,e,g,last){
    if(htr.has(key(cp,ud,e))){if(g===depth)out.push(path.map(i=>DOM[i]));return;}
    if(g===depth||out.length>=cap)return;
    if(g+Math.max(hcp[cp*24+e],hud[ud*24+e])>depth)return;
    for(let i=0;i<NDOM;i++){const f=AX(i);
      if(last>=0){const lf=AX(last);if(f===lf||(f%3===lf%3&&f<lf))continue;}
      path.push(i);dfs(mcp[cp*NDOM+i],mud[ud*NDOM+i],me[e*NDOM+i],g+1,i);path.pop();}}
  dfs(k.cp,k.ud,k.e,0,-1);return out;}
function htrFinish(k){const HT=[1,10,4,13,7,16];const seq=[];let c=fromCoord(k);let d=htrDist(k);
  while(d>0){for(const m of HT){const c2=mul(c,MOVES[m]);const d2=htrDist(toCoord(c2));if(d2===d-1){seq.push(m);c=c2;d=d2;break;}}}return seq;}
function htrOptions(X,extra){const opt=solveHTR(X,false).len;const Xc=fromCoord(X);const rows=[];
  for(let d=opt;d<=opt+extra;d++)for(const s of enumHTR(X,d,3000)){const k=toCoord(applySeq(Xc,s));const f=htrDist(k);
    rows.push({seq:s,len:s.length,fin:f,total:s.length+f,qt:s.filter(m=>m%3!==1).length,k});}
  rows.sort((a,b)=>a.total-b.total||a.len-b.len);return{opt,rows};}

// ===== EO (oś F/B) -> DR (oś U/D) =====
const EOM=[0,1,2,3,4,5,7,9,10,11,12,13,14,16]; // U* R* F2 D* L* B2
const NEOM=EOM.length;
const COMB=new Map(),COMBL=[];for(let m=0;m<4096;m++){let c=0;for(let i=0;i<12;i++)if(m>>i&1)c++;if(c===4){COMB.set(m,COMBL.length);COMBL.push(m);}}
function twistOf(c){let t=0;for(let i=6;i>=0;i--)t=t*3+c.co[i];return t;}
function sliceOf(c){let m=0;for(let i=0;i<12;i++)if(c.ep[i]>=8)m|=1<<i;return COMB.get(m);}
let E=null;
function buildEO(){const mt=new Uint16Array(2187*NEOM),ms=new Uint16Array(495*NEOM);
  for(let t=0;t<2187;t++){const c=solved();let x=t,s=0;for(let i=0;i<7;i++){c.co[i]=x%3;s+=x%3;x=(x/3)|0;}c.co[7]=(3-s%3)%3;
    for(let k=0;k<NEOM;k++)mt[t*NEOM+k]=twistOf(mul(c,MOVES[EOM[k]]));}
  for(let s=0;s<495;s++){const c=solved();const m=COMBL[s];let a=8,b=0;const ep=[];for(let i=0;i<12;i++)ep[i]=(m>>i&1)?a++:b++;c.ep=ep;
    for(let k=0;k<NEOM;k++)ms[s*NEOM+k]=sliceOf(mul(c,MOVES[EOM[k]]));}
  const goal=COMB.get(0xF00);const N=2187*495,d=new Uint8Array(N).fill(255);let fr=[goal];d[goal]=0;let dep=0; // t=0
  while(fr.length){const nx=[];for(const x of fr){const t=(x/495)|0,s=x%495;for(let k=0;k<NEOM;k++){const y=mt[t*NEOM+k]*495+ms[s*NEOM+k];if(d[y]===255){d[y]=dep+1;nx.push(y);}}}fr=nx;dep++;}
  E={mt,ms,d};}
const AXE=k=>(EOM[k]/3)|0;
function eoDist(c){return E.d[twistOf(c)*495+sliceOf(c)];}
// wszystkie sekwencje długości depth kończące w DR i nieprzechodzące przez DR wcześniej
function enumDR(c,depth,cap){const {mt,ms,d}=E;const out=[],path=[];
  function dfs(t,s,g,last){const dd=d[t*495+s];
    if(dd===0){if(g===depth)out.push(path.map(i=>EOM[i]));return;}
    if(g===depth||out.length>=cap||g+dd>depth)return;
    for(let i=0;i<NEOM;i++){const f=AXE(i);
      if(last>=0){const lf=AXE(last);if(f===lf||(f%3===lf%3&&f<lf))continue;}
      path.push(i);dfs(mt[t*NEOM+i],ms[s*NEOM+i],g+1,i);path.pop();}}
  dfs(twistOf(c),sliceOf(c),0,-1);return out;}
function eoFeatures(c){let bc=0,be=0;for(let i=0;i<8;i++)if(c.co[i])bc++;for(let i=8;i<12;i++)if(c.ep[i]<8)be++;return{bc,be};}
function isEO(c){return c.eo.every(x=>x===0);}
function randomEO(){for(;;){const cp=idxPerm(rnd(40320),8),ep=idxPerm(rnd(479001600),12);
  if(parity(cp)!==parity(ep))continue;const co=[];let s=0;for(let i=0;i<7;i++){co[i]=rnd(3);s+=co[i];}co[7]=(3-s%3)%3;
  const c={cp,co,ep,eo:Array(12).fill(0)};if(isDR(c))continue;return c;}}
function randomEOSeq(n){const s=[];let last=-1;while(s.length<n){const k=rnd(NEOM);const f=AXE(k);
  if(last>=0){const lf=AXE(last);if(f===lf||(f%3===lf%3&&f<lf))continue;}s.push(EOM[k]);last=k;}return s;}
function makeEOScramble(X){const P=randomEOSeq(6+rnd(4));const Y=applySeq(X,invSeq(P));
  const A=enumDR(Y,eoDist(Y),1)[0];const Z=applySeq(Y,A);const B=solveDom(toCoord(Z)).sol;
  return simplify(invSeq(A.concat(B)).concat(P));}

// ===== triggery EO → DR =====
// Rozwiązanie = setup (U D F2 B2 R2 L2) + trigger (od pierwszego ćwierćobrotu R/L do końca).
// Rodzina triggera: 8 symetrii zachowujących osie (x2, y2, odbicie R↔L) + dowolny kierunek ostatniego ruchu.
const FACE=m=>(m/3)|0;
const isRL=m=>FACE(m)===1||FACE(m)===4;
const isRLq=m=>isRL(m)&&m%3!==1;          // R R' L L' — zaczynają trigger
const SETUP=[0,1,2,9,10,11,7,16,4,13];           // U U2 U' D D2 D' F2 B2 R2 L2
const SETUP_SET=new Set(SETUP);
const SETUPK=SETUP.map(m=>EOM.indexOf(m));        // indeksy w EOM
const EOMK=m=>EOM.indexOf(m);
const SYMS=(()=>{const out=[];
  for(const x2 of [0,1])for(const y2 of [0,1])for(const mir of [0,1]){
    let map=[0,1,2,3,4,5],flip=false;
    const ap=(mp,fl)=>{map=map.map(f=>mp[f]);if(fl)flip=!flip;};
    if(x2)ap([3,1,5,0,4,2],false);if(y2)ap([0,4,5,3,1,2],false);if(mir)ap([0,4,2,3,1,5],true);
    out.push({map,flip});}
  return out;})();
function symSeq(seq,g){return seq.map(m=>{let p=m%3;if(g.flip&&p!==1)p=2-p;return 3*g.map[FACE(m)]+p;});}
// postać kanoniczna: w ciągach ruchów jednej osi ściany w kolejności U<D, R<L, F<B
function canon(seq){const s=simplify(seq),out=[];let i=0;
  while(i<s.length){let j=i;while(j<s.length&&FACE(s[j])%3===FACE(s[i])%3)j++;out.push(...s.slice(i,j).sort((a,b)=>FACE(a)-FACE(b)));i=j;}
  return out;}
const seqKey=seq=>canon(seq).join(",");
const flipLast=seq=>{const s=seq.slice();const m=s[s.length-1];if(m%3!==1)s[s.length-1]=3*FACE(m)+(2-m%3);return s;};
const EO_GOAL=0*495+COMB.get(0xF00);
function coordApply(x,seq){let t=(x/495)|0,s=x%495;for(const m of seq){const k=EOMK(m);t=E.mt[t*NEOM+k];s=E.ms[s*NEOM+k];}return t*495+s;}
function coordOf(c){return twistOf(c)*495+sliceOf(c);}
function subsetOfCoord(x){const t=(x/495)|0,m=COMBL[x%495];let bc=0,v=t,s=0;
  for(let i=0;i<7;i++){if(v%3)bc++;s+=v%3;v=(v/3)|0;}if((3-s%3)%3)bc++;
  let be=0;for(let i=8;i<12;i++)if(!(m>>i&1))be++;return{bc,be};}
const subName=f=>`${f.bc}c${2*f.be}e`;   // konwencja z materiałów: Y = wszystkie źle położone krawędzie
// rodziny w kolejności częstości (docs/eo-dr), ★ = opisane w źródłach społeczności
const TRIG_SRC=["R*","R U2 L*","R F2 L*","R U L","R U R*","R U' L","R U' R*","R U2 R*","R F2 R*",
  "R U' D2 R","R U D2 R","R U' D2 L*","R F2 D L","R U D2 L*","R U' F2 R","R U B2 L","R F2 D' R","R F2 D' L",
  "R U' F2 L","R F2 U' R","R U F2 R","R F2 U R","R F2 D R","R F2 U' L","R U D' R","R U' B2 L","R U B2 R",
  "R F2 U L","R U D' L","R U F2 L","R U2 D2 L*","R F2 B2 L*","R' F2 D F2 R*","R U' L2 U R*"];
let TRIGS=null;const TRIG_BY_KEY=new Map();
function buildTriggers(){TRIGS=[];
  for(const src of TRIG_SRC){const star=src.endsWith("*"),name=src.replace("*","");const rep=parseMoves(name).normal;
    if(TRIG_BY_KEY.has(seqKey(rep)))continue;
    const fam={id:TRIGS.length,name,star,rep,len:rep.length,members:[],starts:new Map(),d:null,cnt:null};
    for(const g of SYMS)for(const s of [symSeq(rep,g),flipLast(symSeq(rep,g))]){const k=seqKey(s);
      if(TRIG_BY_KEY.has(k))continue;TRIG_BY_KEY.set(k,fam);fam.members.push(s);
      const x=coordApply(EO_GOAL,invSeq(s));if(!fam.starts.has(x))fam.starts.set(x,s);}
    const x0=[...fam.starts.keys()][0];fam.sub=subName(subsetOfCoord(x0));fam.minimal=E.d[x0]===fam.len;
    TRIGS.push(fam);}
  return TRIGS;}
// odległość setupem (U D F2 B2) do stanu, z którego trigger kończy w DR
function trigDist(fam){if(fam.d)return fam.d;const N=2187*495,d=new Uint8Array(N).fill(255);let fr=[];
  for(const x of fam.starts.keys()){d[x]=0;fr.push(x);}let dep=0;
  while(fr.length){const nx=[];for(const x of fr){const t=(x/495)|0,s=x%495;
      for(const k of SETUPK){const y=E.mt[t*NEOM+k]*495+E.ms[s*NEOM+k];if(d[y]===255){d[y]=dep+1;nx.push(y);}}}fr=nx;dep++;}
  const cnt=new Array(21).fill(0);for(let y=0;y<N;y++)if(d[y]!==255&&d[y]+fam.len===E.d[y])cnt[E.d[y]]++;
  fam.d=d;fam.cnt=cnt;return d;}
// losowy stan (współrzędne), w którym optimum = n i setup + trigger z rodziny daje optimum
function pickTrigCoord(fam,n){const d=trigDist(fam);const c=fam.cnt[n];if(!c)return -1;let r=rnd(c);
  for(let y=0;y<d.length;y++)if(d[y]!==255&&E.d[y]===n&&d[y]+fam.len===n&&r--===0)return y;return -1;}
function shuffle(a){for(let i=a.length-1;i>0;i--){const j=rnd(i+1);[a[i],a[j]]=[a[j],a[i]];}return a;}
// pełny stan kostki (EO) o zadanych współrzędnych; permutacje losowe
function cubeFromCoord(x){const t=(x/495)|0,m=COMBL[x%495];const co=[];let v=t,s=0;
  for(let i=0;i<7;i++){co[i]=v%3;s+=v%3;v=(v/3)|0;}co[7]=(3-s%3)%3;
  const eE=shuffle([8,9,10,11]),eN=shuffle([0,1,2,3,4,5,6,7]);const ep=[];for(let i=0;i<12;i++)ep[i]=(m>>i&1)?eE.pop():eN.pop();
  const cp=shuffle([0,1,2,3,4,5,6,7]);if(parity(cp)!==parity(ep))[cp[0],cp[1]]=[cp[1],cp[0]];
  return{cp,co,ep,eo:Array(12).fill(0)};}
// wszystkie optymalne setupy do rodziny: [{setup, trig}]
function enumTrig(fam,x,cap){const d=trigDist(fam),out=[],path=[];
  function dfs(y,last){if(out.length>=cap)return;const dy=d[y];
    if(dy===0){const s=fam.starts.get(y);out.push({setup:path.slice(),trig:s});return;}
    const t=(y/495)|0,s=y%495;
    for(const k of SETUPK){const f=FACE(EOM[k]);
      if(last>=0){const lf=FACE(last);if(f===lf||(f%3===lf%3&&f<lf))continue;}
      const z=E.mt[t*NEOM+k]*495+E.ms[s*NEOM+k];if(d[z]!==dy-1)continue;
      path.push(EOM[k]);dfs(z,EOM[k]);path.pop();}}
  if(d[x]!==255)dfs(x,-1);return out;}
// rozbiór rozwiązania (do DR) na setup + trigger
// R2/L2 przemienne z pierwszym ćwierćobrotem R/L przenosimy do setupu (np. L R2 = R2 L)
function splitTrig(sol){const s=canon(sol);const i=s.findIndex(isRLq);if(i<0)return null;
  let j=i,k=i;while(j>0&&FACE(s[j-1])%3===1)j--;while(k<s.length&&FACE(s[k])%3===1)k++;
  const run=s.slice(j,k);const r=run.filter(m=>m%3===1).concat(run.filter(m=>m%3!==1));
  const t=s.slice(0,j).concat(r,s.slice(k));const i2=t.findIndex(isRLq);
  const setup=t.slice(0,i2),tail=t.slice(i2);
  return{setup,tail,setupOk:setup.every(m=>SETUP_SET.has(m)),fam:TRIG_BY_KEY.get(seqKey(tail))||null};}
