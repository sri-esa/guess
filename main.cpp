#define CROW_MAIN
#include "crow.h"
#include <cstdlib>
#include <ctime>
#include <map>
#include <string>

struct GameSession { int secret; int tries; };
std::map<std::string, GameSession> sessions;
int sessionCounter = 0;

std::string makeSessionId() {
    return "s" + std::to_string(++sessionCounter) + "_" + std::to_string(std::rand());
}

const std::string HTML = R"HTML(<!DOCTYPE html>
<html lang="en"><head><meta charset="UTF-8"/>
<meta name="viewport" content="width=device-width, initial-scale=1.0"/>
<title>Guess.</title>
<link href="https://fonts.googleapis.com/css2?family=Space+Mono:wght@400;700&family=Syne:wght@700;800&display=swap" rel="stylesheet"/>
<style>
:root{--bg:#0a0a0f;--card:#12121a;--border:#2a2a3a;--accent:#7fff6e;--accent2:#ff6e7f;--accent3:#6e9fff;--text:#e8e8f0;--muted:#5a5a7a}
*{box-sizing:border-box;margin:0;padding:0}
body{background:var(--bg);color:var(--text);font-family:'Space Mono',monospace;min-height:100vh;display:flex;align-items:center;justify-content:center}
body::before{content:'';position:fixed;inset:0;background-image:linear-gradient(rgba(127,255,110,0.04) 1px,transparent 1px),linear-gradient(90deg,rgba(127,255,110,0.04) 1px,transparent 1px);background-size:48px 48px;pointer-events:none}
.container{position:relative;z-index:1;width:100%;max-width:480px;padding:24px}
.header{text-align:center;margin-bottom:36px}
.header h1{font-family:'Syne',sans-serif;font-size:3rem;font-weight:800;background:linear-gradient(135deg,var(--accent),var(--accent3));-webkit-background-clip:text;-webkit-text-fill-color:transparent;background-clip:text}
.header p{color:var(--muted);font-size:0.75rem;margin-top:8px;letter-spacing:2px;text-transform:uppercase}
.card{background:var(--card);border:1px solid var(--border);border-radius:16px;padding:32px}
.tries-display{text-align:center;margin-bottom:28px}
.tries-count{font-family:'Syne',sans-serif;font-size:3.5rem;font-weight:800;color:var(--accent);line-height:1;display:block}
.tries-label{font-size:0.65rem;color:var(--muted);letter-spacing:3px;text-transform:uppercase}
.range-row{display:flex;justify-content:space-between;margin-bottom:16px;font-size:0.75rem;color:var(--muted)}
.range-bar{height:3px;background:var(--border);border-radius:2px;margin-bottom:24px;position:relative}
.range-fill{position:absolute;left:0;top:0;bottom:0;background:linear-gradient(90deg,var(--accent3),var(--accent));border-radius:2px;transition:all 0.4s ease}
.input-row{display:flex;gap:10px;margin-bottom:20px}
input[type=number]{flex:1;background:var(--bg);border:1px solid var(--border);color:var(--text);font-family:'Space Mono',monospace;font-size:1.2rem;padding:14px 18px;border-radius:10px;outline:none;transition:border-color 0.2s;-moz-appearance:textfield}
input[type=number]::-webkit-inner-spin-button,input[type=number]::-webkit-outer-spin-button{-webkit-appearance:none}
input[type=number]:focus{border-color:var(--accent)}
button.guess-btn{background:var(--accent);color:#0a0a0f;border:none;font-family:'Syne',sans-serif;font-weight:800;font-size:0.85rem;padding:14px 22px;border-radius:10px;cursor:pointer;text-transform:uppercase;transition:opacity 0.2s}
button.guess-btn:hover{opacity:0.85}
button.guess-btn:disabled{opacity:0.3;cursor:not-allowed}
.feedback{text-align:center;min-height:52px;display:flex;align-items:center;justify-content:center;flex-direction:column;gap:4px}
.feedback-text{font-family:'Syne',sans-serif;font-size:1.3rem;font-weight:700;opacity:0;transform:translateY(6px);transition:opacity 0.3s,transform 0.3s}
.feedback-text.show{opacity:1;transform:translateY(0)}
.feedback-text.high{color:var(--accent2)}.feedback-text.low{color:var(--accent3)}.feedback-text.won{color:var(--accent)}
.feedback-sub{font-size:0.68rem;color:var(--muted);letter-spacing:2px;text-transform:uppercase;opacity:0;transition:opacity 0.4s 0.1s}
.feedback-sub.show{opacity:1}
.history{margin-top:24px;border-top:1px solid var(--border);padding-top:18px}
.history-title{font-size:0.6rem;color:var(--muted);letter-spacing:3px;text-transform:uppercase;margin-bottom:10px}
.history-list{display:flex;flex-wrap:wrap;gap:6px}
.history-chip{font-size:0.72rem;padding:4px 10px;border-radius:20px;background:var(--bg);border:1px solid var(--border);animation:chipIn 0.25s ease both}
.history-chip.high{border-color:rgba(255,110,127,0.4);color:var(--accent2)}
.history-chip.low{border-color:rgba(110,159,255,0.4);color:var(--accent3)}
.history-chip.won{border-color:rgba(127,255,110,0.4);color:var(--accent)}
@keyframes chipIn{from{opacity:0;transform:scale(0.8)}to{opacity:1;transform:scale(1)}}
.new-game-btn{width:100%;margin-top:20px;background:transparent;border:1px solid var(--border);color:var(--muted);font-family:'Space Mono',monospace;font-size:0.75rem;padding:12px;border-radius:10px;cursor:pointer;letter-spacing:1px;text-transform:uppercase;transition:border-color 0.2s,color 0.2s;display:none}
.new-game-btn:hover{border-color:var(--accent);color:var(--accent)}
.new-game-btn.visible{display:block}
</style></head>
<body><div class="container">
<div class="header"><h1>GUESS.</h1><p>1 - 100 &nbsp;·&nbsp; How lucky are you?</p></div>
<div class="card">
<div class="tries-display"><span class="tries-count" id="triesCount">0</span><span class="tries-label">Attempts</span></div>
<div class="range-row"><span id="lo">1</span><span id="hi">100</span></div>
<div class="range-bar"><div class="range-fill" id="rangeFill" style="width:100%"></div></div>
<div class="input-row">
<input type="number" id="guessInput" min="1" max="100" placeholder="???"/>
<button class="guess-btn" id="guessBtn" onclick="submitGuess()">GO</button>
</div>
<div class="feedback"><div class="feedback-text" id="feedbackText"></div><div class="feedback-sub" id="feedbackSub"></div></div>
<div class="history"><div class="history-title">Guesses</div><div class="history-list" id="historyList"></div></div>
<button class="new-game-btn" id="newGameBtn" onclick="newGame()">New Game</button>
</div></div>
<script>
let sid=null,lo=1,hi=100;
async function newGame(){
  lo=1;hi=100;
  document.getElementById('historyList').innerHTML='';
  document.getElementById('triesCount').textContent='0';
  document.getElementById('feedbackText').className='feedback-text';
  document.getElementById('feedbackSub').className='feedback-sub';
  document.getElementById('newGameBtn').classList.remove('visible');
  document.getElementById('guessBtn').disabled=false;
  document.getElementById('guessInput').disabled=false;
  document.getElementById('guessInput').value='';
  document.getElementById('guessInput').focus();
  updateBar();
  const r=await fetch('/new',{method:'POST'});
  const d=await r.json();
  sid=d.session_id;
}
async function submitGuess(){
  const inp=document.getElementById('guessInput');
  const g=parseInt(inp.value);
  if(!g||g<1||g>100){inp.style.borderColor='var(--accent2)';setTimeout(()=>inp.style.borderColor='',600);return;}
  const r=await fetch('/guess',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({session_id:sid,guess:g})});
  const d=await r.json();
  document.getElementById('triesCount').textContent=d.tries;
  const chip=document.createElement('span');
  chip.className='history-chip '+d.result;
  chip.textContent=g;
  document.getElementById('historyList').appendChild(chip);
  if(d.result==='high'){hi=Math.min(hi,g-1);}
  if(d.result==='low'){lo=Math.max(lo,g+1);}
  updateBar();
  document.getElementById('lo').textContent=lo;
  document.getElementById('hi').textContent=hi;
  inp.value='';inp.focus();
  const ft=document.getElementById('feedbackText');
  const fs=document.getElementById('feedbackSub');
  ft.className='feedback-text';fs.className='feedback-sub';
  void ft.offsetWidth;
  if(d.result==='high'){ft.textContent='TOO HIGH';fs.textContent='Go lower';}
  else if(d.result==='low'){ft.textContent='TOO LOW';fs.textContent='Go higher';}
  else{ft.textContent='GOT IT!';fs.textContent='in '+d.tries+' tries';document.getElementById('guessBtn').disabled=true;document.getElementById('guessInput').disabled=true;document.getElementById('newGameBtn').classList.add('visible');}
  ft.className='feedback-text show '+d.result;fs.className='feedback-sub show';
}
function updateBar(){
  const fill=document.getElementById('rangeFill');
  const pct=((lo-1)/99)*100;
  const w=((hi-lo+1)/99)*100;
  fill.style.left=pct+'%';fill.style.width=w+'%';
}
document.getElementById('guessInput').addEventListener('keydown',e=>{if(e.key==='Enter')submitGuess();});
newGame();
</script></body></html>)HTML";

int main(){
    std::srand(std::time(0));
    crow::SimpleApp app;
    CROW_ROUTE(app,"/")([](){
        crow::response res(HTML);
        res.set_header("Content-Type","text/html");
        return res;
    });
    CROW_ROUTE(app,"/new").methods(crow::HTTPMethod::POST)([](){
        std::string sid=makeSessionId();
        sessions[sid]={std::rand()%100+1,0};
        crow::json::wvalue r;
        r["session_id"]=sid;
        return crow::response(r);
    });
    CROW_ROUTE(app,"/guess").methods(crow::HTTPMethod::POST)([](const crow::request& req){
        auto body=crow::json::load(req.body);
        if(!body) return crow::response(400,"Bad JSON");
        std::string sid=body["session_id"].s();
        int guess=body["guess"].i();
        auto it=sessions.find(sid);
        if(it==sessions.end()) return crow::response(404,"Session not found");
        auto& gs=it->second;
        gs.tries++;
        crow::json::wvalue r;
        r["tries"]=gs.tries;
        if(guess>gs.secret) r["result"]="high";
        else if(guess<gs.secret) r["result"]="low";
        else{r["result"]="won";sessions.erase(it);}
        return crow::response(r);
    });
    app.port(8080).multithreaded().run();
    return 0;
}
