# Microsoft Developer Studio Project File - Name="iboshop" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** NICHT BEARBEITEN **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=iboshop - Win32 Debug
!MESSAGE Dies ist kein gültiges Makefile. Zum Erstellen dieses Projekts mit NMAKE
!MESSAGE verwenden Sie den Befehl "Makefile exportieren" und führen Sie den Befehl
!MESSAGE 
!MESSAGE NMAKE /f "iboshop.mak".
!MESSAGE 
!MESSAGE Sie können beim Ausführen von NMAKE eine Konfiguration angeben
!MESSAGE durch Definieren des Makros CFG in der Befehlszeile. Zum Beispiel:
!MESSAGE 
!MESSAGE NMAKE /f "iboshop.mak" CFG="iboshop - Win32 Debug"
!MESSAGE 
!MESSAGE Für die Konfiguration stehen zur Auswahl:
!MESSAGE 
!MESSAGE "iboshop - Win32 Release" (basierend auf  "Win32 (x86) Console Application")
!MESSAGE "iboshop - Win32 Debug" (basierend auf  "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""$/iboshop-ep", YRAAAAAA"
# PROP Scc_LocalPath "."
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "iboshop - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 1
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /c
# ADD BASE RSC /l 0x407 /d "NDEBUG"
# ADD RSC /l 0x407 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 /nologo /subsystem:console /machine:I386
# Begin Custom Build
OutDir=.\Release
TargetName=iboshop
InputPath=.\Release\iboshop.exe
SOURCE="$(InputPath)"

"$(OutDir)$(TargetName)" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	copy iboshop.cgi  iboshop.cgx 
	copy Ibocart.pm Ibocart.px 
	copy Ibodata.pm Ibodata.px 
	copy Ibouser.pm Ibouser.px 
	copy Ibossp.pm Ibossp.px 
	copy Ibosb.pm Ibosb.px 
	copy Ibopay.pm Ibopay.px 
	copy Iboesd.pm Iboesd.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+//" iboshop.cgx 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^#[^!].*//" iboshop.cgx 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/##.*//" iboshop.cgx 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+$//" iboshop.cgx 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+$//" Ibodata.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+//" Ibodata.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^#[^!].*//" Ibodata.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/##.*//" Ibodata.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+$//" Ibocart.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+//" Ibocart.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^#[^!].*//" Ibocart.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/##.*//" Ibocart.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/use CGI::Carp qw.*//" iboshop.cgx 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+//" Ibouser.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^#[^!].*//" Ibouser.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/##.*//" Ibouser.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+$//" Ibouser.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+//" Ibossp.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^#[^!].*//" Ibossp.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/##.*//" Ibossp.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+$//" Ibossp.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+//" Ibosb.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^#[^!].*//" Ibosb.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/##.*//" Ibosb.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+$//" Ibosb.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+$//" Ibossp.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+//" Ibopay.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^#[^!].*//" Ibopay.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/##.*//" Ibopay.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+$//" Ibopay.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^#[^!].*//" Iboesd.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/##.*//" Iboesd.px 
	\work\shoppilot-ep\bin\perl -p -i.bak -e "s/^\s+$//" Iboesd.px 
	copy iboshop.cgx  \work\shoppilot-ep\bin\iboshop.cgx 
	copy ibocart.px  \work\shoppilot-ep\bin\Ibocart.px 
	copy ibodata.px  \work\shoppilot-ep\bin\Ibodata.px 
	copy ibouser.px  \work\shoppilot-ep\bin\Ibouser.px 
	copy ibossp.px  \work\shoppilot-ep\bin\Ibossp.px 
	copy ibosb.px  \work\shoppilot-ep\bin\Ibosb.px 
	copy ibopay.px  \work\shoppilot-ep\bin\Ibopay.px 
	copy iboesd.px  \work\shoppilot-ep\bin\Iboesd.px 
	copy *.isl \work\shoppilot-ep\bin 
	
# End Custom Build

!ELSEIF  "$(CFG)" == "iboshop - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /c
# ADD BASE RSC /l 0x407 /d "_DEBUG"
# ADD RSC /l 0x407 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib md5.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# Begin Custom Build
OutDir=.\Debug
TargetName=iboshop
InputPath=.\Debug\iboshop.exe
SOURCE="$(InputPath)"

"$(OutDir)$(TargetName)" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	copy iboshop.cgi  iboshop.cgx 
	copy Ibocart.pm Ibocart.px 
	copy Ibodata.pm Ibodata.px 
	copy Ibouser.pm Ibouser.px 
	copy Ibossp.pm Ibossp.px 
	copy Ibosb.pm Ibosb.px 
	copy Ibopay.pm Ibopay.px 
	copy Iboesd.pm Iboesd.px 
	copy iboshop.cgx  \work\shoppilot-ep\bin\iboshop.cgx 
	copy ibocart.px  \work\shoppilot-ep\bin\Ibocart.px 
	copy ibodata.px  \work\shoppilot-ep\bin\Ibodata.px 
	copy ibouser.px  \work\shoppilot-ep\bin\Ibouser.px 
	copy ibossp.px  \work\shoppilot-ep\bin\Ibossp.px 
	copy ibosb.px  \work\shoppilot-ep\bin\Ibosb.px 
	copy ibopay.px  \work\shoppilot-ep\bin\Ibopay.px 
	copy iboesd.px  \work\shoppilot-ep\bin\Iboesd.px 
	copy *.isl \work\shoppilot-ep\bin 
	
# End Custom Build

!ENDIF 

# Begin Target

# Name "iboshop - Win32 Release"
# Name "iboshop - Win32 Debug"
# Begin Source File

SOURCE=.\deutsch.isl
# End Source File
# Begin Source File

SOURCE=.\english.isl
# End Source File
# Begin Source File

SOURCE=.\ibocart.pm
# End Source File
# Begin Source File

SOURCE=.\ibodata.pm
# End Source File
# Begin Source File

SOURCE=.\Iboesd.pm
# End Source File
# Begin Source File

SOURCE=.\ibonews.cgi
# End Source File
# Begin Source File

SOURCE=.\ibopay.pm
# End Source File
# Begin Source File

SOURCE=.\Ibosb.pm
# End Source File
# Begin Source File

SOURCE=.\iboshop.cgi
# End Source File
# Begin Source File

SOURCE=.\Ibossp.pm
# End Source File
# Begin Source File

SOURCE=.\Ibouser.pm
# End Source File
# End Target
# End Project
