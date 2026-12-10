#!/usr/bin/env python3
"""
Make a GIF from the binary histogram frames written by the simulation programs.

File format (all values unsigned 32-bit ints):
  header: 1 value  = histogram size S
  then:   frames one after another, each S x S values,
          row-major, cell index = cy * S + cx (row 0 = bottom of the view)

Usage:
  python3 tools/hist_gif.py [frames.bin] [out.gif]
"""
import sys
import numpy as np
from matplotlib import colormaps
from PIL import Image

infile = sys.argv[1] if len(sys.argv) > 1 else "frames.bin"
outfile = sys.argv[2] if len(sys.argv) > 2 else "hist.gif"

SCALE = 2      # every histogram cell becomes SCALE x SCALE pixels
FPS = 20

data = np.fromfile(infile, dtype=np.uint32)
size = int(data[0])                          # header: histogram size
cells = data[1:]
if size == 0 or len(cells) % (size * size) != 0:
    sys.exit(f"{infile}: {len(cells)} values do not split into {size}x{size} frames "
             "(old file without header, or the run did not finish?)")
frames = cells.reshape(-1, size, size)
print(f"{len(frames)} frames of {size}x{size}, {frames[0].sum()} particles in view in frame 0")

# log scale, otherwise the dense clump is white and everything else is black;
# one fixed maximum for all frames so brightness means the same in every frame
logs = np.log1p(frames.astype(np.float32))
vmax = logs.max()
cmap = colormaps["inferno"]

images = []
for f in logs:
    rgb = (cmap(f / vmax)[:, :, :3] * 255).astype(np.uint8)   # numbers -> colors
    rgb = np.flipud(rgb)                                      # row 0 is the bottom, images start at the top
    img = Image.fromarray(rgb).resize((size * SCALE, size * SCALE), Image.NEAREST)
    images.append(img)

images[0].save(outfile, save_all=True, append_images=images[1:],
               duration=1000 // FPS, loop=0)
print(f"saved {outfile}")
