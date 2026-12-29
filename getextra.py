import json,re,subprocess,urllib.parse,concurrent.futures,os,hashlib
os.makedirs("src",exist_ok=True)
data=json.load(open("extra.json"))
files={k:v[0] for k,v in data.items()}
a={v[0]:v[1] for v in data.values()}
def get(item):
 k,p=item
 for ref in ['52ceb8232052f43e60090dbdccc6eff7d0252ac2', 'master']:
  url='https://raw.githubusercontent.com/sgossner/VSCO-2-CE/'+ref+'/'+urllib.parse.quote(p)
  if subprocess.call(['curl','-fsSL','--max-time','35',url,'-o','src/'+k+'.wav']):continue
  b=open('src/'+k+'.wav','rb').read()
  if hashlib.sha1(b'blob '+str(len(b)).encode()+b'\0'+b).hexdigest()==a[p]:
   print(k,len(b));return
 raise RuntimeError(k)

with concurrent.futures.ThreadPoolExecutor(7) as e:list(e.map(get,files.items()))
