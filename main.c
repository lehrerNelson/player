#include <dirent.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
static const char *html =
    "<!doctype html><meta charset=utf-8><title>Player "
    "C</"
    "title><style>body{background:#0f2027;color:#fff;font-family:Georgia;text-align:center;padding:"
    "3rem}#w{position:fixed;right:1rem;bottom:1rem;width:min(19rem,92vw);max-height:92vh;overflow:"
    "auto;background:linear-gradient(#3a3f4a,#14161c);border:2px solid "
    "#777;border-radius:8px;padding:.6rem;box-shadow:0 8px 30px "
    "#000;text-align:left}#d{background:#061106;box-shadow:inset 0 0 18px #ff8c1a55,0 0 6px "
    "#d4ff3f66,0 0 14px #ff8c1a44;color:#39ff39;font-family:monospace;padding:.5rem;border:inset "
    "2px "
    "#555;white-space:nowrap;overflow:hidden}button.on{color:#39ff39;border-color:#39ff39}button{"
    "background:#22262f;color:#ddd;border:1px outset #888;border-radius:3px;padding:.35rem "
    ".55rem;cursor:pointer}.grupo{border:2px solid "
    "#fff;border-radius:8px;padding:.5rem;margin:.5rem 0}.grupo h3{margin:0 0 "
    ".4rem;font-size:.75rem;letter-spacing:.18em}.sliders{display:flex;justify-content:space-"
    "around;text-align:center;font-size:.62rem;color:#39ff39}input[type=range]{writing-mode:"
    "vertical-lr;direction:rtl;height:clamp(2.5rem,12vh,3.8rem);width:1rem;accent-color:#39ff39}#"
    "lista{display:block;max-height:8rem;overflow:auto}#lista "
    "button{display:block;width:100%;text-align:left;background:#061106;color:#39ff39;border:0;"
    "font-family:monospace}</style><h1>⚡ Player em C</h1><div id=w><canvas id=vis width=280 "
    "height=70 style='width:100%;background:#061106;border:inset 2px #555'></canvas><div "
    "id=d>Nenhuma faixa</div><audio id=a></audio><canvas id=seno width=280 height=54 "
    "style='width:100%;cursor:pointer' "
    "onclick='a.currentTime=a.duration*event.offsetX/this.offsetWidth'></canvas><div id=relogio "
    "style='color:#39ff39;font-family:monospace;text-align:right'>0:00 / 0:00</div><p><button "
    "class=on onclick='monta();ctx.resume();a.play();this.classList.add(`on`)'>▶</button> <button "
    "onclick='a.pause()'>⏸</button> <button "
    "onclick='lista.style.display=lista.style.display==`block`?`none`:`block`;this.classList."
    "toggle(`on`)'>PL</button></p><div class=grupo><h3>TRANSPORTE · EQ · BALANÇO</h3><div "
    "class=sliders><div><input type=range min=0 max=1 step=.01 value=.25 "
    "oninput='vol(this.value)'><br>Volume</div><div><input class=eq type=range min=-12 max=12 "
    "value=0 oninput='eq(0,this.value)'><br>Graves</div><div><input class=eq type=range min=-12 "
    "max=12 value=0 oninput='eq(1,this.value)'><br>Médios</div><div><input class=eq type=range "
    "min=-12 max=12 value=0 oninput='eq(2,this.value)'><br>Agudos</div><div><input id=vels "
    "type=range min=.1 max=3 step=.1 value=.6 disabled oninput='vel(this.value)'><br><button "
    "onclick='balanco();this.classList.toggle(`on`)'>Balanco</button></div><div><input id=esps "
    "type=range min=0 max=.6 step=.05 value=.35 disabled oninput='espamt(this.value)'><br><button "
    "onclick='espacial();this.classList.toggle(`on`)'>Espacial</button></div></div></div><div "
    "id=lista></div></"
    "div><script>a.volume=.25;setInterval(()=>{if(a.duration)d.style.background=`linear-gradient("
    "to right,#ff8c1a ${a.currentTime/a.duration*100}%,#061106 "
    "${a.currentTime/a.duration*100}%)`;relogio.textContent=Math.floor(a.currentTime/"
    "60)+`:`+String(Math.floor(a.currentTime%60)).padStart(2,`0`)+` / "
    "`+Math.floor(a.duration/60)+`:`+String(Math.floor(a.duration%60)).padStart(2,`0`);let "
    "g2=seno.getContext(`2d`),tt=performance.now()/"
    "1000;g2.clearRect(0,0,280,54);g2.strokeStyle=`#39ff39`;g2.shadowColor=`#39ff39`;g2.shadowBlur="
    "6;g2.beginPath();for(let x=0;x<280;x++){let "
    "onda=window.onda,y=onda?18+(onda[Math.floor(x/280*onda.length)]-128)/128*15:18+Math.sin(x/"
    "280*6.283)*(window.amp||4)+Math.exp(-Math.pow(x-(a.duration?a.currentTime/"
    "a.duration*280:0),2)/"
    "300)*14;x?g2.lineTo(x,y):g2.moveTo(x,y)}g2.stroke();if(a.duration){}},50);let "
    "ctx,filtros,pan,lfo,prof,cruz,lig=0,lig2=0,master;function "
    "monta(){if(ctx!=undefined)return;ctx=new AudioContext();let "
    "src=ctx.createMediaElementSource(a);filtros=[`lowshelf`,`peaking`,`highshelf`].map((x,j)=>{"
    "let f=ctx.createBiquadFilter();f.type=x;f.frequency.value=[200,1000,4000][j];return f});let "
    "sp=ctx.createChannelSplitter(2),mg=ctx.createChannelMerger(2);cruz=[ctx.createGain(),ctx."
    "createGain()];cruz[0].gain.value=0;cruz[1].gain.value=0;let "
    "hp=[ctx.createBiquadFilter(),ctx.createBiquadFilter()];hp.forEach(f=>{f.type=`highpass`;f."
    "frequency.value=300});pan=ctx.createStereoPanner();lfo=ctx.createOscillator();lfo.frequency."
    "value=.6;prof=ctx.createGain();prof.gain.value=0;lfo.connect(prof);prof.connect(pan.pan);lfo."
    "start();master=ctx.createGain();master.gain.value=a.volume;src.connect(filtros[0]);filtros[0]."
    "connect(filtros[1]);filtros[1].connect(filtros[2]);filtros[2].connect(sp);sp.connect(mg,0,0);"
    "sp.connect(mg,1,1);sp.connect(hp[0],0);hp[0].connect(cruz[0]);cruz[0].connect(mg,0,1);sp."
    "connect(hp[1],1);hp[1].connect(cruz[1]);cruz[1].connect(mg,0,0);mg.connect(pan);pan.connect("
    "master);let "
    "an=ctx.createAnalyser();an.fftSize=2048;master.connect(an);an.connect(ctx.destination);let "
    "dados=new "
    "Uint8Array(an.frequencyBinCount),g=vis.getContext(`2d`),bandas=[[20,120,`#39ff39`],[120,400,`#"
    "00e5ff`],[400,1200,`#ffea00`],[1200,4000,`#ff4081`],[4000,12000,`#b388ff`]];function "
    "desenha(){requestAnimationFrame(desenha);an.getByteFrequencyData(dados);window.onda=new "
    "Uint8Array(an.fftSize);an.getByteTimeDomainData(window.onda);g.clearRect(0,0,280,70);bandas."
    "forEach(b=>{g.strokeStyle=b[2];g.lineWidth=1;g.shadowColor=b[2];g.shadowBlur=6;g.beginPath();"
    "for(let x=0;x<280;x++){let "
    "f=b[0]+(b[1]-b[0])*((x+performance.now()/8)%280)/280,i=Math.floor(f/(ctx.sampleRate/"
    "2)*dados.length),y=68-dados[i]/"
    "255*64;x?g.lineTo(x,y):g.moveTo(x,y)}g.stroke()})}desenha();document.querySelectorAll(`.eq`)."
    "forEach((s,i)=>filtros[i].gain.value=s.value)}function "
    "eq(i,v){monta();ctx.resume();filtros[i].gain.value=v}function "
    "vol(v){a.volume=v;if(master)master.gain.value=v}function "
    "vel(v){monta();lfo.frequency.value=v}function "
    "balanco(){monta();ctx.resume();lig=lig?0:1;prof.gain.value=lig?.8:0;vels.disabled=lig?false:"
    "true}function "
    "espacial(){monta();ctx.resume();lig2=lig2?0:1;esps.disabled=lig2?false:true;espamt(esps.value)"
    "}function espamt(v){if(cruz){cruz[0].gain.value=lig2?-v:0;cruz[1].gain.value=lig2?-v:0}}let "
    "arrastando=0,dx,dy;d.style.cursor=`move`;w.onpointerdown=e=>{if(e.target.closest(`button,"
    "input,canvas,#lista`))return;arrastando=1;dx=e.clientX-w.offsetLeft;dy=e.clientY-w.offsetTop;"
    "w.setPointerCapture(e.pointerId)};w.onpointermove=e=>{if(arrastando){w.style.left=(e.clientX-"
    "dx)+`px`;w.style.top=(e.clientY-dy)+`px`;w.style.right=`auto`;w.style.bottom=`auto`}};w."
    "onpointerup=()=>arrastando=0;fetch(`/"
    "lista`).then(r=>r.json()).then(x=>{x.sort();if(x[0]){a.src=`/musicas/"
    "`+encodeURIComponent(x[0]);d.textContent=x[0];monta();ctx.resume();a.play().catch(()=>{})}x."
    "forEach(n=>{let "
    "b=document.createElement(`button`);b.textContent=n;b.onclick=()=>{a.src=`/musicas/"
    "`+encodeURIComponent(n);d.textContent=n;monta();ctx.resume();a.play()};lista.appendChild(b)})}"
    ")</script>";
static void sendall(int c, const char *s, int n) {
    while (n > 0) {
        int r = send(c, s, n, 0);
        if (r <= 0)
            return;
        s += r;
        n -= r;
    }
}
static void texto(int c, const char *t, const char *b) {
    char h[512];
    int n = snprintf(
        h, sizeof h,
        "HTTP/1.1 200 OK\r\nContent-Type: %s\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",
        t, strlen(b));
    sendall(c, h, n);
    sendall(c, b, strlen(b));
}
static int hex(char x) {
    return x >= '0' && x <= '9'   ? x - '0'
           : x >= 'a' && x <= 'f' ? x - 'a' + 10
           : x >= 'A' && x <= 'F' ? x - 'A' + 10
                                  : 0;
}
static void decode(char *s) {
    char *o = s;
    while (*s) {
        if (*s == '%' && s[1] && s[2]) {
            *o++ = hex(s[1]) * 16 + hex(s[2]);
            s += 3;
        } else
            *o++ = *s++;
    }
    *o = 0;
}
int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0), o = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &o, sizeof o);
    struct sockaddr_in a = {0};
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    bind(s, (void *)&a, sizeof a);
    listen(s, 16);
    printf("http://127.0.0.1:8080\n");
    while (1) {
        int c = accept(s, 0, 0);
        char b[8192] = {0};
        recv(c, b, sizeof b - 1, 0);
        char path[1024] = {0};
        sscanf(b, "%*s %1023s", path);
        decode(path);
        if (!strcmp(path, "/"))
            texto(c, "text/html; charset=utf-8", html);
        else if (!strcmp(path, "/lista")) {
            char out[8192] = "[", *p = out + 1;
            DIR *d = opendir("musicas");
            struct dirent *e;
            int first = 1;
            while (d && (e = readdir(d))) {
                if (e->d_name[0] == '.')
                    continue;
                p += sprintf(p, "%s\"%s\"", first ? "" : ",", e->d_name);
                first = 0;
            }
            if (d)
                closedir(d);
            strcat(out, "]");
            texto(c, "application/json", out);
        } else if (!strncmp(path, "/musicas/", 9) && !strstr(path, "..")) {
            FILE *f = fopen(path + 1, "rb");
            if (!f)
                texto(c, "text/plain", "nao encontrado");
            else {
                fseek(f, 0, SEEK_END);
                long z = ftell(f), ini = 0, fim = z - 1;
                char *r = strcasestr(b, "\r\nRange: bytes=");
                if (r)
                    sscanf(r + 15, "%ld-%ld", &ini, &fim);
                if (fim >= z)
                    fim = z - 1;
                char h[512];
                int n = snprintf(h, sizeof h,
                                 "HTTP/1.1 %s\r\nContent-Type: audio/mpeg\r\nAccept-Ranges: "
                                 "bytes\r\nContent-Range: bytes %ld-%ld/%ld\r\nContent-Length: "
                                 "%ld\r\nConnection: close\r\n\r\n",
                                 r ? "206 Partial Content" : "200 OK", ini, fim, z, fim - ini + 1);
                sendall(c, h, n);
                fseek(f, ini, SEEK_SET);
                char buf[65536];
                long falta = fim - ini + 1;
                while (falta > 0) {
                    int q = fread(buf, 1, falta > 65536 ? 65536 : falta, f);
                    if (q <= 0)
                        break;
                    sendall(c, buf, q);
                    falta -= q;
                }
                fclose(f);
            }
        } else
            texto(c, "text/plain", "404");
        close(c);
    }
}
