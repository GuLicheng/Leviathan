FILES = [
    "E:\\Library\\Leviathan\\images\\3.png"
]

LINE = "=================================================================="

from PIL import Image
import zxingcpp

img = Image.open(FILES[0]).convert("RGB")
res = zxingcpp.read_barcodes(img)

print(LINE)
for r in res:
    print(r.text)
print(LINE) 
