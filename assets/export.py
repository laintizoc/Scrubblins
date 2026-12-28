"""Lossless 1:1 PNG sheets and palettes for inspection or reuse outside the GBA."""
import json
from PIL import Image

ROLES = ['shy', 'sleepy', 'builder', 'acrobat', 'rosa', 'mampf']
ROWS = {'BUGS':6, 'REACT':2, 'GRIP':2, 'YUCK':1, 'PROFILE':1}
UI = dict(brush_menu=136, pause_menu=136, done_hint=16, choices=16, headers=24, day_options=40, snack_options=56, setup_help=16,
          start_hint=16, setup_title=24, settings=160, mode_rows=24, auto_hint=16,
          surface_labels=24, edit_titles=24, edit_hint=16)

def untile(data,w,h):
    assert len(data)==w*h
    image=Image.new('P',(w,h))
    for pos in range(0,len(data),64):
        tile=Image.frombytes('P',(8,8),data[pos:pos+64])
        image.paste(tile,((pos//8)%w,(pos//8)//w*8))
    return image

def sheet(frames,cols):
    w,h=frames[0].size
    result=Image.new('P',(cols*w,((len(frames)+cols-1)//cols)*h))
    for i,frame in enumerate(frames):
        assert frame.size==(w,h)
        result.paste(frame,(i%cols*w,i//cols*h))
    return result

def export(root,catalogs):
    art=catalogs['de']
    data={name:values for name,(values,_) in art['arrays'].items()}
    palette=bytes.fromhex(''.join(art['pal']))
    def save(name,image,transparent=False,colors=palette):
        path=root/(name+'.png')
        path.parent.mkdir(parents=True,exist_ok=True)
        im=image.copy()
        im.putpalette(colors)
        if transparent: im.info['transparency']=0
        im.convert('RGBA' if transparent else 'RGB').save(path,optimize=True)
    save('backgrounds/mouth',art['bg'])
    save('backgrounds/gums',art['bare'])
    save('backgrounds/evening',art['bg'],colors=bytes.fromhex(''.join(
        art['twilight'].get(c,c) for c in art['pal'])))
    save('backgrounds/parade',untile(data['parade'],240,24))
    # Each row of the chart has seven aligned patches from the in-game buffer.
    chart=Image.new('P',(7*24,24*32))
    for i in range(24):
        _,_,w,h,half=data['patches'][i*5:i*5+5]
        for j in range(7):
            off=half*2+j*w*h
            patch=Image.frombytes('P',(w,h),data['crowns'][off:off+w*h])
            chart.paste(patch,(j*24+(24-w)//2,i*32+(32-h)//2))
    save('sprites/teeth',chart,True)
    manifest={}
    for name,frames in art['groups'].items():
        if name=='BAH': continue
        category='characters' if name in ROWS or name in ('SWAY','BITE') else 'sprites'
        cols=ROWS.get(name,len(frames))
        key=category+'/'+name.lower()
        save(key,sheet(frames,cols),True)
        manifest[key]={'size':frames[0].size,'frames':len(frames),'columns':cols}
    for i,name in enumerate(ROLES):
        frames=[]
        for group,count in ROWS.items():
            frames+=art['groups'][group][i*count:(i+1)*count]
        save('characters/roles/'+name,sheet(frames,6),True)
    (root/'sprites/frames.json').write_text(json.dumps(manifest,indent=2)+'\n')
    for key,width,split in [('brushes',96,64),('buttons',128,64)]:
        for lang,ctx in catalogs.items():
            if key=='brushes' and lang!='de': continue
            raw=ctx['arrays'][key][0]
            block=width*32
            frames=[]
            for offset in range(0,len(raw),block):
                frame=Image.new('P',(width,32))
                frame.paste(untile(raw[offset:offset+split*32],split,32),(0,0))
                frame.paste(untile(raw[offset+split*32:offset+block],width-split,32),(split,0))
                frames.append(frame)
            save('sprites/brushes' if key=='brushes' else f'ui/{lang}/buttons',sheet(frames,1),True)
    for lang,ctx in catalogs.items():
        save(f'ui/{lang}/speech',ctx['groups']['BAH'][0],True)
        for key,height in UI.items():
            raw=ctx['arrays'][key][0]
            save(f'ui/{lang}/{key}',untile(raw,240,len(raw)//240))
            assert len(raw)%(240*height)==0
    glyphs=Image.new('P',(16*6,8*((len(art['font'])+15)//16)))
    for i,(key,rows) in enumerate(art['font'].items()):
        for y,bits in enumerate(bytes.fromhex(rows)):
            for x in range(5):
                if bits&(16>>x): glyphs.putpixel((i%16*6+x,i//16*8+y),art['pal'].index('ffffff'))
    save('fonts/pixel',glyphs,True)
    (root/'fonts/glyphs.json').write_text(json.dumps(art['font'],ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    def hex15(c):
        return ''.join(f'{((c>>s)&31)*255//31:02x}' for s in (0,5,10))
    colors={name:[hex15(c) for c in data[name]] for name in ('palette','evening','objects','shades','fades')}
    colors['source']=art['pal']
    for name,values in colors.items():
        cols=6 if name=='shades' else 16
        swatches=Image.new('RGB',(cols,(len(values)+cols-1)//cols))
        swatches.putdata([tuple(bytes.fromhex(x)) for x in values])
        (root/'palettes').mkdir(exist_ok=True)
        swatches.resize((cols*8,swatches.height*8),Image.Resampling.NEAREST).save(root/f'palettes/{name}.png')
    (root/'palettes/colors.json').write_text(json.dumps(colors,indent=2)+'\n')
