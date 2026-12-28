.AUTODEPEND

.PATH.obj = C:\CKS\OUTPUT

#		*Translator Definitions*
CC = bcc +CKS.CFG
TASM = TASM
TLIB = tlib
TLINK = tlink
LIBPATH = C:\BORLANDC\LIB;C:\CKS\LIB
INCLUDEPATH = C:\BORLANDC\INCLUDE;C:\CKS\INCLUDE


#		*Implicit Rules*
.c.obj:
  $(CC) -c {$< }

.cpp.obj:
  $(CC) -c {$< }

#		*List Macros*


EXE_dependencies =  \
 report.obj \
 show_m~1.obj \
 mappv.obj \
 introd.obj \
 encrypt.obj \
 motplan.obj \
 auto_out.obj \
 auto_in.obj \
 energy.obj \
 shelf.obj \
 robolist.obj \
 mock_h~1.obj \
 move.obj \
 mock.obj \
 robonum.obj \
 input.obj \
 main_m~1.obj \
 welcome.obj \
 draw.obj \
 login.obj \
 bmp.obj \
 ghz.obj \
 hz.obj \
 main.obj \
 mouse.obj \
 svga.obj \
 map.obj \
 item.obj \
 wms.obj \
 wms_ui.obj

#		*Explicit Rules*
c:\cks\output\cks.exe: cks.cfg $(EXE_dependencies)
  $(TLINK) /v/x/c/P-/L$(LIBPATH) @&&|
c0h.obj+
c:\cks\output\report.obj+
c:\cks\output\show_m~1.obj+
c:\cks\output\mappv.obj+
c:\cks\output\introd.obj+
c:\cks\output\encrypt.obj+
c:\cks\output\motplan.obj+
c:\cks\output\auto_out.obj+
c:\cks\output\auto_in.obj+
c:\cks\output\energy.obj+
c:\cks\output\shelf.obj+
c:\cks\output\robolist.obj+
c:\cks\output\mock_h~1.obj+
c:\cks\output\move.obj+
c:\cks\output\mock.obj+
c:\cks\output\robonum.obj+
c:\cks\output\input.obj+
c:\cks\output\main_m~1.obj+
c:\cks\output\welcome.obj+
c:\cks\output\draw.obj+
c:\cks\output\login.obj+
c:\cks\output\bmp.obj+
c:\cks\output\ghz.obj+
c:\cks\output\hz.obj+
c:\cks\output\main.obj+
c:\cks\output\mouse.obj+
c:\cks\output\svga.obj+
c:\cks\output\map.obj+
c:\cks\output\item.obj+
c:\cks\output\wms.obj+
c:\cks\output\wms_ui.obj
c:\cks\output\cks
		# no map file
graphics.lib+
emu.lib+
mathh.lib+
ch.lib
|


#		*Individual File Dependencies*
report.obj: cks.cfg src\report.c 
	$(CC) -c src\report.c

show_m~1.obj: cks.cfg src\show_m~1.c 
	$(CC) -c src\show_m~1.c

mappv.obj: cks.cfg src\mappv.c 
	$(CC) -c src\mappv.c

introd.obj: cks.cfg src\introd.c 
	$(CC) -c src\introd.c

encrypt.obj: cks.cfg src\encrypt.c 
	$(CC) -c src\encrypt.c

motplan.obj: cks.cfg src\motplan.c 
	$(CC) -c src\motplan.c

auto_out.obj: cks.cfg src\auto_out.c 
	$(CC) -c src\auto_out.c

auto_in.obj: cks.cfg src\auto_in.c 
	$(CC) -c src\auto_in.c

energy.obj: cks.cfg src\energy.c 
	$(CC) -c src\energy.c

shelf.obj: cks.cfg src\shelf.c 
	$(CC) -c src\shelf.c

robolist.obj: cks.cfg src\robolist.c 
	$(CC) -c src\robolist.c

mock_h~1.obj: cks.cfg src\mock_h~1.c 
	$(CC) -c src\mock_h~1.c

move.obj: cks.cfg src\move.c 
	$(CC) -c src\move.c

mock.obj: cks.cfg src\mock.c 
	$(CC) -c src\mock.c

robonum.obj: cks.cfg src\robonum.c 
	$(CC) -c src\robonum.c

input.obj: cks.cfg src\input.c 
	$(CC) -c src\input.c

main_m~1.obj: cks.cfg src\main_m~1.c 
	$(CC) -c src\main_m~1.c

welcome.obj: cks.cfg src\welcome.c 
	$(CC) -c src\welcome.c

draw.obj: cks.cfg src\draw.c 
	$(CC) -c src\draw.c

login.obj: cks.cfg src\login.c 
	$(CC) -c src\login.c

bmp.obj: cks.cfg src\bmp.c 
	$(CC) -c src\bmp.c

ghz.obj: cks.cfg src\ghz.c 
	$(CC) -c src\ghz.c

hz.obj: cks.cfg src\hz.c 
	$(CC) -c src\hz.c

main.obj: cks.cfg src\main.c 
	$(CC) -c src\main.c

mouse.obj: cks.cfg src\mouse.c 
	$(CC) -c src\mouse.c

svga.obj: cks.cfg src\svga.c 
	$(CC) -c src\svga.c

map.obj: cks.cfg src\map.c 
	$(CC) -c src\map.c

item.obj: cks.cfg src\item.c 
	$(CC) -c src\item.c

#		*Compiler Configuration File*
cks.cfg: cks.mak
  copy &&|
-mh
-O2
-G
-vi
-wpro
-weas
-wpre
-nC:\CKS\OUTPUT
-I$(INCLUDEPATH)
-L$(LIBPATH)
| cks.cfg



wms.obj: cks.cfg src\wms.c
	$(CC) -c src\wms.c

wms_ui.obj: cks.cfg src\wms_ui.c
	$(CC) -c src\wms_ui.c
