from PIL import Image
import numpy as np, os, base64, io
src=r"C:\temp\T3BB.png"; outdir=r"D:\Xdrive\PLC-PIE\docs\assets"
img=Image.open(src).convert("RGB"); w,h=img.size
a=np.asarray(img).astype(np.int16)
def classify(r,g,b):
    if g>70 and g>r+20 and g>b+15: return (24,150,105)
    if b>80 and b>r+15: return (35,105,150)
    if r>110 and r>g+35 and r>b+35: return (170,55,55)
    lum=0.299*r+0.587*g+0.114*b
    if lum>210: return (246,246,242)
    if lum>160: return (205,208,206)
    if lum>110: return (135,140,146)
    if lum>70: return (65,71,79)
    return (18,21,25)
flat=np.zeros_like(a,dtype=np.uint8)
for y in range(h):
 for x in range(w):
  flat[y,x]=classify(*a[y,x])
Image.fromarray(flat).save(os.path.join(outdir,"T3BB-flat-reference.png"))
buf=io.BytesIO(); Image.fromarray(flat).save(buf,format="PNG",optimize=True)
b64=base64.b64encode(buf.getvalue()).decode()
svg=f'''<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" width="{w}" height="{h}" viewBox="0 0 {w} {h}">
  <title>T3BB panel</title>
  <rect x="0" y="0" width="{w}" height="{h}" fill="#ffffff"/>
  <image x="0" y="0" width="{w}" height="{h}" xlink:href="data:image/png;base64,{b64}" href="data:image/png;base64,{b64}" preserveAspectRatio="none"/>
</svg>'''
open(os.path.join(outdir,"T3BB-high-fidelity.svg"),"w",encoding="utf-8").write(svg)
print("written", os.path.getsize(os.path.join(outdir,"T3BB-high-fidelity.svg")), "flat", os.path.getsize(os.path.join(outdir,"T3BB-flat-reference.png")))
