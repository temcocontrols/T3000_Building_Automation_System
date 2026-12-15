from PIL import Image
import os
src=r"C:\temp\T3BB.png"
outdir=r"D:\Xdrive\PLC-PIE\docs\assets"
img=Image.open(src).convert("RGB")
# Screenshot-style crops for the writeup: full panel, input/output header, lower wiring/WiFi area.
w,h=img.size
crops=[
 ("T3BB-full-panel.png", (0,0,w,h)),
 ("T3BB-io-header.png", (0,0,w,170)),
 ("T3BB-lower-panel.png", (0,300,w,h)),
]
for name,box in crops:
    crop=img.crop(box)
    crop.save(os.path.join(outdir,name))
    print(name, crop.size, os.path.getsize(os.path.join(outdir,name)))
