import base64,threading,http.server,functools,numpy as np,sys
from playwright.sync_api import sync_playwright
class Q(http.server.SimpleHTTPRequestHandler):
  def log_message(s,*a):pass
srv=http.server.ThreadingHTTPServer(('127.0.0.1',0),functools.partial(Q,directory='.'));threading.Thread(target=srv.serve_forever,daemon=True).start()
class Pg:
  def __init__(s):
    s.p=sync_playwright().start(); s.b=s.p.chromium.launch(); s.errs=[]; s.g=s.b.new_page(); s.g.on('pageerror',lambda e:s.errs.append(str(e)[:300]))
    s.g.goto('http://127.0.0.1:%d/bake.html'%srv.server_address[1]); s.g.wait_for_timeout(1500)
    s.g.evaluate("()=>{window.requestAnimationFrame=()=>0}")
  def ev(s,js,a=None): return s.g.evaluate(js,a)
  def street(s,st,n,sea,t=100):
    w,h,d=s.ev("([a,b,c,t])=>{const r=BK.street(a,b,c,t);return[r.w,r.h,BK.enc(r)]}",[st,n,sea,t]); return np.frombuffer(base64.b64decode(d),np.uint16).reshape(h,w)
  def back(s,st,n,sea,t=100):
    return [(q['p'],np.frombuffer(base64.b64decode(q['d']),np.uint16).reshape(q['h'],q['w'])) for q in s.ev("([a,b,c,t])=>BK.back(a,b,c,t).map(l=>({p:l.par,w:l.w,h:l.h,d:BK.enc(l.d)}))",[st,n,sea,t])]
def rgb(a,bg=(200,220,240)):
  o=np.zeros(a.shape+(3,),np.uint8); o[...,0]=(a>>11)*255//31; o[...,1]=((a>>5)&63)*255//63; o[...,2]=(a&31)*255//31; o[a==0x0821]=bg; return o
