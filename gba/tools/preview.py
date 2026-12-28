"""Turn two 32-bit mGBA recordings into 2x nearest-neighbour README previews."""
from pathlib import Path
from PIL import Image

docs=Path('../docs')
for folder in ('animations','screenshots'):
    (docs/folder).mkdir(parents=True,exist_ok=True)
for lang in ('de','en'):
    frames=[]
    with Path(f'build/{lang}.rgba').open('rb') as raw:
        while pixels:=raw.read(240*160*4):
            frame=Image.frombytes('RGBA',(240,160),pixels).convert('RGB')
            frames.append(frame.resize((480,320),Image.Resampling.NEAREST))
    assert len(frames)==623, 'Expected 32-bit libmgba capture'
    for title,i in [('title',13),('menu',63),('brushes',90),('zone',123),('chewing',183),('front',368),
                    ('pause',465),('redo',487)]:
        frames[i].save(docs/f'screenshots/{title}-{lang}.png')
    dest=docs/f'animations/scrubblins-{lang}.gif'
    frames[0].save(dest,save_all=True,append_images=frames[1:],loop=0,
                   duration=50,disposal=1,optimize=True)
    with Image.open(dest) as gif:
        ms=0
        for i in range(gif.n_frames):
            gif.seek(i)
            ms+=gif.info['duration']
        gif.load()
        assert ms==50*len(frames)
        print(dest, gif.size,ms,'ms')
