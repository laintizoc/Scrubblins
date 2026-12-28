"""Generate one ROM header with shared art and per-language interface tiles."""
import argparse
import json
from pathlib import Path
import runpy

ROOT = Path(__file__).resolve().parent
LANGS = ('de', 'en')
UI = {'brush_menu', 'pause_menu', 'done_hint', 'choices', 'headers', 'buttons', 'day_options', 'snack_options', 'setup_help',
      'start_hint', 'setup_title', 'settings', 'mode_rows', 'auto_hint', 'surface_labels',
      'edit_titles', 'edit_hint', 'speech'}
LENGTHS = dict(brush_names=3, speeds=3, pause_items=3, areas=6, buttons=3, day=2, snacks=3, modes=3, surfaces=2, states=3,
               **{'continue': 2})
LIMITS = dict(brush_title=14, brush_names=11, speeds=9, pause_items=18, no_stars=19,
              quit_question=23, quit_info=35, open_area=23, open_info=35, yes=5, again=8,
              title=12, areas=13, pause=11, complete=11, buttons=8, choose=6, brush=6,
              disgust=5, day=8, snack_question=25, snacks=7, settings=15, options=10,
              other_language=7, area_time=35, seconds=1, loose_mode=16, back=8,
              done=8, zones=6, modes=18, countdown=6, now=6, surfaces=19,
              states=9, chart=11, change=8, **{'continue': 6})

def render(lang):
    path = ROOT.parent / 'localization' / (lang + '.json')
    text = json.loads(path.read_text(encoding='utf-8'))
    if text.keys() != LIMITS.keys():
        raise ValueError(f'{path}: check keys {text.keys() ^ LIMITS.keys()}')
    for key, value in text.items():
        labels = value if key in LENGTHS else [value]
        if (not isinstance(labels, list) or len(labels) != LENGTHS.get(key, 1)
                or any(not isinstance(s, str) or not 1 <= len(s) <= LIMITS[key]
                       for s in labels)):
            raise ValueError(f'{path}: {key} needs {LENGTHS.get(key, 1)} labels of up to {LIMITS[key]} characters')
    art = runpy.run_path(str(ROOT / 'art.py'), init_globals={'T': text})
    arrays = art['arrays']
    speech = art['sprite_offsets']['BAH']
    objects = arrays['sprites'][0]
    arrays['speech'] = (objects[speech:speech+512], 1)
    return art

def emit(out, name, data, size):
    tp = 'unsigned short' if size == 2 else 'unsigned char'
    print(f'static const {tp} {name}[] __attribute__((aligned(4))) = {{', file=out)
    for i in range(0,len(data),32):
        print(','.join(map(str,data[i:i+32]))+',',file=out)
    print('};',file=out)

def header(out, graphics):
    base = graphics[0]
    offsets = base['sprite_offsets']
    for other in graphics[1:]:
        assert offsets == other['sprite_offsets']
        assert other['arrays'].keys() == base['arrays'].keys()
    for name, pos in offsets.items():
        print(f'#define {name} {pos//32}', file=out)
    for name,(data,size) in base['arrays'].items():
        if name in UI:
            print(f'#define {name.upper()}_SIZE {len(data)}',file=out)
            for lang, art in zip(LANGS,graphics):
                values,unit = art['arrays'][name]
                assert size == unit == 1 and len(values)==len(data), name
                emit(out, name+'_'+lang, values, unit)
            refs = ', '.join(name+'_'+lang for lang in LANGS)
            print(f'static const unsigned char *const {name}[] = {{{refs}}};',file=out)
        else:
            for other in graphics[1:]:
                values = other['arrays'][name][0]
                if name == 'sprites':
                    # The initial button and speech bubble are overwritten on language change.
                    values = bytearray(values)
                    for key,n in [('BUTTON',4096),('BAH',512)]:
                        start=offsets[key]
                        values[start:start+n]=data[start:start+n]
                assert data == values, f'{name} must be identical across languages'
            emit(out,name,data,size)

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path, nargs='?')
    parser.add_argument('--export',action='store_true')
    args=parser.parse_args()
    graphics=[render(lang) for lang in LANGS]
    if args.output:
        tmp=args.output.with_suffix('.tmp')
        with tmp.open('w') as stream:
            header(stream,graphics)
        tmp.replace(args.output)
    if args.export:
        from export import export
        export(ROOT,dict(zip(LANGS,graphics)))
