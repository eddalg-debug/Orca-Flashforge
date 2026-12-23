from pathlib import Path
import sys
root=Path(sys.argv[1])
src=root/'src/slic3r/GUI/Plater.cpp'
s=src.read_text(encoding='utf8')
assert 'C5.inc' not in s
anchor='scrolled_sizer->Add(spliter_2, 0, wxEXPAND);'
pos=s.index(anchor,s.index('Sidebar::Sidebar(Plater *parent)'))+len(anchor)
assert 'add printer content' in s[pos:pos+150]
src.with_name('C5.inc').write_bytes(Path(__file__).with_name('C5.inc').read_bytes())
s=s[:pos]+'\n#include "C5.inc"\n'+s[pos:]
src.write_bytes(('#include <wx/choice.h>\n#include <wx/stattext.h>\n#include <wx/msgdlg.h>\n'+s).encode())
