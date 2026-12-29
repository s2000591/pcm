import json,re,subprocess,urllib.parse,concurrent.futures,os,hashlib
os.makedirs("src",exist_ok=True)
files=json.load(open("files.json"))
a={'Brass/F Horn/sus/MOHorn_sus_C3_v2_1.wav': '9f89dc248404a1a1e0240035ac5fa55c89e9c9cd', 'Percussion/Anvil_Hit1_v1_Sum.wav': 'd1036ec300d539baad7dd5c22defa2097e17a20d', 'Percussion/Glock/glock_medium_C5.wav': 'db079c70946137f543820b6a6ac023d0afaac47c', 'Percussion/Marimba/Marimba_hit_Outrigger_C4_loud_01.wav': 'fe3ec22b99ed4afdd007d0107d925669e7e1d4c9', 'Strings/Harp/KSHarp_C3_mf.wav': '20e91e167e86132bb16601f682c90444779d8a23', 'Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_C4_p.wav': '9f876cafa572a8719e2e93fc994c5303992b8e62', 'Woodwinds/Flute/susvib/LDFlute_susvib_C4_v1_1.wav': '7be22f8b86e5dc405a10f51dd71d44712d23c9aa'}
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
