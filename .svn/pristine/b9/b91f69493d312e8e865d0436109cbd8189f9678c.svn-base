# Microsoft Developer Studio Project File - Name="istool" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** NICHT BEARBEITEN **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=istool - Win32 Release
!MESSAGE Dies ist kein gültiges Makefile. Zum Erstellen dieses Projekts mit NMAKE
!MESSAGE verwenden Sie den Befehl "Makefile exportieren" und führen Sie den Befehl
!MESSAGE 
!MESSAGE NMAKE /f "istool.mak".
!MESSAGE 
!MESSAGE Sie können beim Ausführen von NMAKE eine Konfiguration angeben
!MESSAGE durch Definieren des Makros CFG in der Befehlszeile. Zum Beispiel:
!MESSAGE 
!MESSAGE NMAKE /f "istool.mak" CFG="istool - Win32 Release"
!MESSAGE 
!MESSAGE Für die Konfiguration stehen zur Auswahl:
!MESSAGE 
!MESSAGE "istool - Win32 Release" (basierend auf  "Win32 (x86) Application")
!MESSAGE "istool - Win32 Debug" (basierend auf  "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""$/spilot-ep", RIAAAAAA"
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "istool - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir ".\Release"
# PROP BASE Intermediate_Dir ".\Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 0
# PROP Output_Dir ".\Release"
# PROP Intermediate_Dir ".\Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /c
# ADD CPP /nologo /MT /W3 /GX /O2 /I "HTMLEditor/HTMLIncludes/" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /Yu"stdafx.h" /FD /c
# SUBTRACT CPP /Fr
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x407 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x407 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 htmlhelp.lib wininet.lib /nologo /subsystem:windows /map /machine:I386 /out:".\Release/spilot.exe" /libpath:"HTMLEditor"
# SUBTRACT LINK32 /profile /pdb:none /nodefaultlib
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Kopieren nach ShopPilot
PostBuild_Cmds=copy release\spilot.exe \work\shoppilot-ep\bin\spilot.exe
# End Special Build Tool

!ELSEIF  "$(CFG)" == "istool - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir ".\Debug"
# PROP BASE Intermediate_Dir ".\Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir ".\Debug"
# PROP Intermediate_Dir ".\Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "HTMLEditor/HTMLIncludes/" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Fr /Yu"stdafx.h" /c
# ADD BASE MTL /nologo /D "_DEBUG" /win32
# ADD MTL /D "_DEBUG" /mktyplib203 /win32
# SUBTRACT MTL /nologo
# ADD BASE RSC /l 0x407 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x407 /i "VisualForms/" /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386
# ADD LINK32 wininet.lib htmlhelp.lib /nologo /subsystem:windows /profile /debug /machine:I386 /out:".\Debug/spilot.exe"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Kopieren nach ShopPilot
PostBuild_Cmds=copy debug\spilot.exe \work\shoppilot-ep\bin\spilot.exe
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "istool - Win32 Release"
# Name "istool - Win32 Debug"
# Begin Group "Quellcodedateien"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;hpj;bat;for;f90"
# Begin Source File

SOURCE=.\Admin.cpp
DEP_CPP_ADMIN=\
	".\Admin.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\AdmUser.cpp
DEP_CPP_ADMUS=\
	".\AdmUser.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\align.cpp
DEP_CPP_ALIGN=\
	".\htmleditor\align.h"\
	
NODEP_CPP_ALIGN=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\ambients.cpp
DEP_CPP_AMBIE=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtview.h"\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	".\htmleditor\site.h"\
	
NODEP_CPP_AMBIE=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\artikeloptionenview.cpp
DEP_CPP_ARTIK=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolMView.h"\
	".\istoolrightview.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\OrderItemInfo.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\viewtabelem.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\memdc.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\BddDlg.cpp
DEP_CPP_BDDDL=\
	".\Admin.h"\
	".\BddDlg.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolMView.h"\
	".\MultiMap.h"\
	".\OrderItemInfo.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\BddExDlg.cpp
DEP_CPP_BDDEX=\
	".\Admin.h"\
	".\BddExDlg.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\BddUsrDlg.cpp
DEP_CPP_BDDUS=\
	".\Admin.h"\
	".\BddUsrDlg.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\CartLayoutPg.cpp
DEP_CPP_CARTL=\
	".\CartLayoutPg.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\CartProp.cpp
DEP_CPP_CARTP=\
	".\CartLayoutPg.h"\
	".\CartProp.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\CatAttrib.cpp
DEP_CPP_CATAT=\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\CatObj.cpp
DEP_CPP_CATOB=\
	"..\..\md5\code\MD5Checksum.h"\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\childfrm.cpp
DEP_CPP_CHILD=\
	".\htmleditor\childfrm.h"\
	
NODEP_CPP_CHILD=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\colorlis.cpp
DEP_CPP_COLOR=\
	".\htmleditor\colorlis.h"\
	
NODEP_CPP_COLOR=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\CopyFilesContinue.cpp
DEP_CPP_COPYF=\
	".\CopyFilesContinue.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\CopyfilesDlg.cpp
DEP_CPP_COPYFI=\
	".\CatObj.h"\
	".\CopyFilesContinue.h"\
	".\CopyfilesDlg.h"\
	".\FtpUtils.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\ProgDlg.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\crtopt.cpp
DEP_CPP_CRTOP=\
	".\htmleditor\crtopt.h"\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	
NODEP_CPP_CRTOP=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\crtview.cpp
DEP_CPP_CRTVI=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatObj.h"\
	".\FilesTreeCtrl.h"\
	".\htmleditor\align.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\htmleditor\docevent.h"\
	".\HTMLEditor\HTMLIncludes\triedcid.h"\
	".\HTMLEditor\HTMLIncludes\TRIEDIID.h"\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	".\htmleditor\inshtml.h"\
	".\htmleditor\insscrpt.h"\
	".\htmleditor\instable.h"\
	".\htmleditor\nudge.h"\
	".\htmleditor\optfiltr.h"\
	".\htmleditor\optglyph.h"\
	".\htmleditor\optmisc.h"\
	".\htmleditor\optuiact.h"\
	".\htmleditor\site.h"\
	".\htmleditor\tagmenu.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\istoolrightview.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
NODEP_CPP_CRTVI=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\DatenbankErstellen1.cpp
DEP_CPP_DATEN=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\DatenbankErstellen1.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\od_bulkset.h"\
	".\od_catsets.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\DatenLadenDlg.cpp
DEP_CPP_DATENL=\
	".\DatenLadenDlg.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Db.cpp
DEP_CPP_DB_CP=\
	".\Admin.h"\
	".\CatObj.h"\
	".\Db.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\DbOptions.cpp
DEP_CPP_DBOPT=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\DbOptions.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\DbReplication.cpp
DEP_CPP_DBREP=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\DbReplication.h"\
	".\DBStatusDlg.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\DBStatusDlg.cpp
DEP_CPP_DBSTA=\
	".\DBStatusDlg.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\dhshwui.cpp
DEP_CPP_DHSHW=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtview.h"\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	".\htmleditor\site.h"\
	
NODEP_CPP_DHSHW=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\dhuihndl.cpp
DEP_CPP_DHUIH=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	".\htmleditor\site.h"\
	".\istool.h"\
	
NODEP_CPP_DHUIH=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Dib.cpp
DEP_CPP_DIB_C=\
	".\Dib.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\DIBStatic.cpp
DEP_CPP_DIBST=\
	".\Dib.h"\
	".\DIBStatic.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\DirDialog.cpp
DEP_CPP_DIRDI=\
	".\DirDialog.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\DlgMessageEx.cpp
DEP_CPP_DLGME=\
	".\DlgMessageEx.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\docevent.cpp
DEP_CPP_DOCEV=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtview.h"\
	".\htmleditor\docevent.h"\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	".\htmleditor\site.h"\
	".\MainFrm.h"\
	".\MultiViewSplitter.h"\
	".\viewtab.h"\
	".\visualforms\ExtToolBar.h"\
	
NODEP_CPP_DOCEV=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\DoImport.cpp
DEP_CPP_DOIMP=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\DlgMessageEx.h"\
	".\DoImport.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\DynDialogEx.cpp
DEP_CPP_DYNDI=\
	".\DynDialogEx.h"\
	".\DynDialogItemEx.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\DynDialogItemEx.cpp
DEP_CPP_DYNDIA=\
	".\DynDialogItemEx.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\EditList.cpp
DEP_CPP_EDITL=\
	".\Admin.h"\
	".\CatObj.h"\
	".\EditList.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\EinstAnwend.cpp
DEP_CPP_EINST=\
	".\EinstAnwend.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FileDialogs.cpp
DEP_CPP_FILED=\
	".\FileDialogs.h"\
	".\FilePreviewDialog.h"\
	".\StdAfx.h"\
	".\Util.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FileImport.cpp
DEP_CPP_FILEI=\
	".\Admin.h"\
	".\CatObj.h"\
	".\DoImport.h"\
	".\FileImport.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FilePreviewDialog.cpp
DEP_CPP_FILEP=\
	".\FilePreviewDialog.h"\
	".\StdAfx.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FilePreviewDialog.h
# End Source File
# Begin Source File

SOURCE=.\FilePropsDlg.cpp
DEP_CPP_FILEPR=\
	".\FilePropsDlg.h"\
	".\FilesTreeCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FilesMView.cpp
DEP_CPP_FILES=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CartProp.h"\
	".\CatObj.h"\
	".\FilesMView.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\HaendlerProp.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolMView.h"\
	".\istoolrightview.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\LoginProp.h"\
	".\MainFrm.h"\
	".\MessageProp.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\OrderItemInfo.h"\
	".\OrderProp.h"\
	".\OrderZKDlg.h"\
	".\PageDlg.h"\
	".\PropertyPageExt.h"\
	".\SearchProp.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TabDlg.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	".\webbrowser2.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FilesTreeCtrl.cpp
DEP_CPP_FILEST=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FilePropsDlg.h"\
	".\FilesMView.h"\
	".\FilesTreeCtrl.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\HTMLView.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FilterObj.cpp
DEP_CPP_FILTE=\
	".\CatObj.h"\
	".\FilterObj.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FlatHeaderCtrl.cpp
DEP_CPP_FLATH=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatHeaderFiledsDlg.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolMView.h"\
	".\MultiMap.h"\
	".\OrderItemInfo.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FlatHeaderFiledsDlg.cpp
DEP_CPP_FLATHE=\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatHeaderFiledsDlg.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FlatListCtrl.cpp
DEP_CPP_FLATL=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolMView.h"\
	".\MultiMap.h"\
	".\OrderItemInfo.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FlatVListCtrl.cpp
DEP_CPP_FLATV=\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatVListCtrl.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FrameDlg.cpp
DEP_CPP_FRAME=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\FrameDlg.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FtpOption1.cpp
DEP_CPP_FTPOP=\
	".\FtpOption1.h"\
	".\FtpTest.h"\
	".\ftptrctl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FtpTest.cpp
DEP_CPP_FTPTE=\
	".\FtpOption1.h"\
	".\FtpTest.h"\
	".\ftptrctl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ftptrctl.cpp
DEP_CPP_FTPTR=\
	".\ftptrctl.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\FtpUtils.cpp
DEP_CPP_FTPUT=\
	".\CatObj.h"\
	".\FtpUtils.h"\
	".\ProgDlg.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\GetFiles.cpp
DEP_CPP_GETFI=\
	".\GetFiles.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\HaendlerEigenPg1.cpp
DEP_CPP_HAEND=\
	".\Admin.h"\
	".\CatObj.h"\
	".\HaendlerEigenPg1.h"\
	".\HaendlerErw.h"\
	".\HaendlerProp.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\HaendlerEigenPg1.h
# End Source File
# Begin Source File

SOURCE=.\HaendlerErw.cpp
DEP_CPP_HAENDL=\
	".\HaendlerErw.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\HaendlerImpressumPg.cpp
DEP_CPP_HAENDLE=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\HaendlerImpressumPg.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\HaendlerMinderPg.cpp
DEP_CPP_HAENDLER=\
	".\CatObj.h"\
	".\HaendlerMinderPg.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\HaendlerProp.cpp
DEP_CPP_HAENDLERP=\
	".\Admin.h"\
	".\CatObj.h"\
	".\HaendlerEigenPg1.h"\
	".\HaendlerImpressumPg.h"\
	".\HaendlerMinderPg.h"\
	".\HaendlerProp.h"\
	".\HaendlerRabattPg.h"\
	".\HaendlerSonstPg.h"\
	".\HaendlerVersandPg.h"\
	".\HaendlerZahlartAusw1.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\HaendlerRabattPg.cpp
DEP_CPP_HAENDLERR=\
	".\CatObj.h"\
	".\HaendlerRabattPg.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\HaendlerSonstPg.cpp
DEP_CPP_HAENDLERS=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\HaendlerSonstPg.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\HaendlerSonstPg.h
# End Source File
# Begin Source File

SOURCE=.\HaendlerVersandPg.cpp
DEP_CPP_HAENDLERV=\
	".\CatObj.h"\
	".\HaendlerVersandPg.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\HaendlerZahlartAusw1.cpp
DEP_CPP_HAENDLERZ=\
	".\Admin.h"\
	".\CatObj.h"\
	".\HaendlerZahlartAusw1.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\HTMLView.cpp
DEP_CPP_HTMLV=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FilesTreeCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\HTMLView.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\viewtabelem.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\iadvsink.cpp
DEP_CPP_IADVS=\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	".\htmleditor\site.h"\
	
NODEP_CPP_IADVS=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\iclisite.cpp
DEP_CPP_ICLIS=\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	".\htmleditor\site.h"\
	
NODEP_CPP_ICLIS=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\idocsite.cpp
DEP_CPP_IDOCS=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtview.h"\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	".\htmleditor\site.h"\
	
NODEP_CPP_IDOCS=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\iipsite.cpp
DEP_CPP_IIPSI=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtview.h"\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	".\htmleditor\site.h"\
	
NODEP_CPP_IIPSI=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ImportDlg.cpp
DEP_CPP_IMPOR=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\ImportDlg.h"\
	".\istool.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\InsertFileDlg.cpp
DEP_CPP_INSER=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\InsertFileDlg.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\inshtml.cpp
DEP_CPP_INSHT=\
	".\htmleditor\inshtml.h"\
	
NODEP_CPP_INSHT=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\insscrpt.cpp
DEP_CPP_INSSC=\
	".\htmleditor\insscrpt.h"\
	
NODEP_CPP_INSSC=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\instable.cpp
DEP_CPP_INSTA=\
	".\htmleditor\instable.h"\
	
NODEP_CPP_INSTA=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\IsFileDlg.cpp
DEP_CPP_ISFIL=\
	".\IsFileDlg.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\istool.cpp
DEP_CPP_ISTOO=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FilesTreeCtrl.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\HTMLView.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolMView.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\OrderItemInfo.h"\
	".\Shop.h"\
	".\Splash.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\istool.rc
# End Source File
# Begin Source File

SOURCE=.\IstoolAuftrListView.cpp
DEP_CPP_ISTOOL=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\FilesTreeCtrl.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\HTMLView.h"\
	".\istool.h"\
	".\IstoolAuftrListView.h"\
	".\IstoolAuftrSView.h"\
	".\istoolDoc.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\MultiMap.h"\
	".\OrderItemInfo.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\IstoolAuftrSView.cpp
DEP_CPP_ISTOOLA=\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\IstoolAuftrListView.h"\
	".\IstoolAuftrSView.h"\
	".\OrderItemInfo.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\istoolDoc.cpp
DEP_CPP_ISTOOLD=\
	".\Admin.h"\
	".\anwddlg.h"\
	".\artikeloptionenview.h"\
	".\BddDlg.h"\
	".\BddExDlg.h"\
	".\BddUsrDlg.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\CopyfilesDlg.h"\
	".\DatenbankErstellen1.h"\
	".\Db.h"\
	".\DbOptions.h"\
	".\DbReplication.h"\
	".\EditList.h"\
	".\EinstAnwend.h"\
	".\Einstsheet.h"\
	".\FileImport.h"\
	".\FilesTreeCtrl.h"\
	".\FilterObj.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\FlatVListCtrl.h"\
	".\FtpOption1.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\HTMLView.h"\
	".\InsertFileDlg.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolKundenListView.h"\
	".\IstoolKundenSView.h"\
	".\IstoolMView.h"\
	".\istoolrightview.h"\
	".\IstoolRVKunden.h"\
	".\istoolrvsubkat.h"\
	".\KundenPage1.h"\
	".\KundenPage2.h"\
	".\KundenPage3.h"\
	".\KundenSheet.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\LizenzDlg.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\MyPropertyPage1.h"\
	".\MyPropertySheet.h"\
	".\NeuesLayoutDlg.h"\
	".\od_tabselect.h"\
	".\od_tabselect_subcat.h"\
	".\od_tabselect_user.h"\
	".\OptionPage1.h"\
	".\OptionTree.h"\
	".\OrderItemInfo.h"\
	".\PagePreviewWnd.h"\
	".\PageSheet.h"\
	".\PageSPage1.h"\
	".\ProgDlg.h"\
	".\Projekteigenschaften.h"\
	".\PropertyPageExt.h"\
	".\SBuilderDlg.h"\
	".\Shop.h"\
	".\ShopWizzard.h"\
	".\Sprache.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\StyleTempl.h"\
	".\SubCatalogNeuDlg.h"\
	".\TabDlg.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\viewtabelem.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFText.h"\
	".\visualforms\VFView.h"\
	".\VorlagenVerz.h"\
	".\VpeListCtrl.h"\
	".\WaehrungDlg.h"\
	".\webbrowser.h"\
	".\webbrowser2.h"\
	{$(INCLUDE)}"htmlhelp.h"\
	
# End Source File
# Begin Source File

SOURCE=.\IstoolKundenListView.cpp
DEP_CPP_ISTOOLK=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\FilesTreeCtrl.h"\
	".\FilterObj.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\FlatVListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\HTMLView.h"\
	".\istool.h"\
	".\IstoolAuftrListView.h"\
	".\IstoolAuftrSView.h"\
	".\istoolDoc.h"\
	".\IstoolKundenListView.h"\
	".\IstoolRVKunden.h"\
	".\KundenPage1.h"\
	".\KundenPage2.h"\
	".\KundenPage3.h"\
	".\KundenSheet.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\OrderItemInfo.h"\
	".\PropertyPageExt.h"\
	".\SendMailDlg.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\viewtabelem.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\IstoolKundenSView.cpp
DEP_CPP_ISTOOLKU=\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\FlatVListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\IstoolAuftrListView.h"\
	".\IstoolAuftrSView.h"\
	".\IstoolKundenListView.h"\
	".\IstoolKundenSView.h"\
	".\OrderItemInfo.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\IstoolMidFrame.cpp
DEP_CPP_ISTOOLM=\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\IstoolAuftrSView.h"\
	".\IstoolKundenSView.h"\
	".\IstoolMidFrame.h"\
	".\IstoolMView.h"\
	".\OrderItemInfo.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\IstoolMView.cpp
DEP_CPP_ISTOOLMV=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FilesTreeCtrl.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\HTMLView.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolMView.h"\
	".\istoolrightview.h"\
	".\istoolrvsubkat.h"\
	".\ItemDlg.h"\
	".\ItemExPage1.h"\
	".\ItemExSheet.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\OrderItemInfo.h"\
	".\PropertyPageExt.h"\
	".\Schnellansicht.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\SuchenDlg.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\viewtabelem.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\istoolrightview.cpp
DEP_CPP_ISTOOLR=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatObj.h"\
	".\FilesTreeCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\HTMLView.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\istoolrightview.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\viewtabelem.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\IstoolRVKunden.cpp
DEP_CPP_ISTOOLRV=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatVListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolKundenListView.h"\
	".\IstoolRVKunden.h"\
	".\KundenPage1.h"\
	".\KundenPage2.h"\
	".\KundenPage3.h"\
	".\KundenSheet.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\viewtabelem.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\istoolrvsubkat.cpp
DEP_CPP_ISTOOLRVS=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolMView.h"\
	".\istoolrvsubkat.h"\
	".\ItemExPage1.h"\
	".\ItemExSheet.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\OrderItemInfo.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\viewtabelem.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ItemDlg.cpp
DEP_CPP_ITEMD=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\ItemDlg.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ItemExPage1.cpp
DEP_CPP_ITEME=\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\ItemExPage1.h"\
	".\ItemExSheet.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ItemExSheet.cpp
DEP_CPP_ITEMEX=\
	".\Admin.h"\
	".\CatObj.h"\
	".\istoolDoc.h"\
	".\istoolrvsubkat.h"\
	".\ItemExPage1.h"\
	".\ItemExSheet.h"\
	".\MultiMap.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ItemPage1.cpp
DEP_CPP_ITEMP=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\istoolrightview.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\MultiMap.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\itempage2.cpp
DEP_CPP_ITEMPA=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\istoolrightview.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\MultiMap.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\itempage3.cpp
DEP_CPP_ITEMPAG=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\istoolrightview.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\MultiMap.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\itempage4.cpp
DEP_CPP_ITEMPAGE=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\istoolrightview.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\ItemVarDlg.h"\
	".\MultiMap.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\itempage5.cpp
DEP_CPP_ITEMPAGE5=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\istoolrightview.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\MultiMap.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\itempage6.cpp
DEP_CPP_ITEMPAGE6=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\istoolrightview.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\MultiMap.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ItemSheet.cpp
DEP_CPP_ITEMS=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatObj.h"\
	".\FilesTreeCtrl.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtview.h"\
	".\istoolDoc.h"\
	".\IstoolMView.h"\
	".\istoolrightview.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\OrderItemInfo.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ItemVarDlg.cpp
DEP_CPP_ITEMV=\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\ItemVarDlg.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\KundenFilterDlg.cpp
DEP_CPP_KUNDE=\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FilterObj.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\KundenFilterDlg.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\KundenPage1.cpp
DEP_CPP_KUNDEN=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\KundenPage1.h"\
	".\KundenPage2.h"\
	".\KundenPage3.h"\
	".\KundenSheet.h"\
	".\PropertyPageExt.h"\
	".\StdAfx.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\KundenPage2.cpp
DEP_CPP_KUNDENP=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\KundenPage1.h"\
	".\KundenPage2.h"\
	".\KundenPage3.h"\
	".\KundenSheet.h"\
	".\PropertyPageExt.h"\
	".\StdAfx.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\KundenPage3.cpp
DEP_CPP_KUNDENPA=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\KundenPage1.h"\
	".\KundenPage2.h"\
	".\KundenPage3.h"\
	".\KundenSheet.h"\
	".\MultiMap.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\KundenSheet.cpp
DEP_CPP_KUNDENS=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolRVKunden.h"\
	".\KundenPage1.h"\
	".\KundenPage2.h"\
	".\KundenPage3.h"\
	".\KundenSheet.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\LBSpinButtonCtrl.cpp
DEP_CPP_LBSPI=\
	".\LBSpinButtonCtrl.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\LBTabCtrl.cpp
DEP_CPP_LBTAB=\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\LizenzDlg.cpp
DEP_CPP_LIZEN=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\LizenzDlg.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\LizenzInfoDlg.cpp
DEP_CPP_LIZENZ=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\LizenzInfoDlg.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\LizenzInfoDlg2.cpp
DEP_CPP_LIZENZI=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\LizenzInfoDlg2.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\LoginLayoutPg.cpp
DEP_CPP_LOGIN=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\LoginLayoutPg.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\LoginProp.cpp
DEP_CPP_LOGINP=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\LoginLayoutPg.h"\
	".\LoginProp.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\MainFrm.cpp
DEP_CPP_MAINF=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CatObj.h"\
	".\FilesMView.h"\
	".\FilesTreeCtrl.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\HTMLView.h"\
	".\istool.h"\
	".\IstoolAuftrSView.h"\
	".\istoolDoc.h"\
	".\IstoolKundenSView.h"\
	".\IstoolMView.h"\
	".\istoolrightview.h"\
	".\IstoolRVKunden.h"\
	".\istoolrvsubkat.h"\
	".\ItemExPage1.h"\
	".\ItemExSheet.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\KundenPage1.h"\
	".\KundenPage2.h"\
	".\KundenPage3.h"\
	".\KundenSheet.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\MainFrm.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\OrderItemInfo.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\Splash.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\viewtabelem.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\MD5Checksum.cpp
DEP_CPP_MD5CH=\
	".\MD5Checksum.h"\
	".\MD5ChecksumDefines.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\MessageLayoutPg.cpp
DEP_CPP_MESSA=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\MessageLayoutPg.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\MessageProp.cpp
DEP_CPP_MESSAG=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\MessageLayoutPg.h"\
	".\MessageProp.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\MultiMap.cpp
DEP_CPP_MULTI=\
	".\CatObj.h"\
	".\MultiMap.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\MultiViewSplitter.cpp
DEP_CPP_MULTIV=\
	".\MultiViewSplitter.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\MyPropertyPage1.cpp
DEP_CPP_MYPRO=\
	".\Admin.h"\
	".\CatObj.h"\
	".\DirDialog.h"\
	".\DoImport.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\ImportDlg.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\MyPropertyPage1.h"\
	".\MyPropertySheet.h"\
	".\NewShop_Erw2.h"\
	".\Shop.h"\
	".\ShopWizzard.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\StyleTempl.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\WebIndexDlg.h"\
	
# End Source File
# Begin Source File

SOURCE=.\MyPropertySheet.cpp
DEP_CPP_MYPROP=\
	".\CatObj.h"\
	".\MyPropertyPage1.h"\
	".\MyPropertySheet.h"\
	".\Shop.h"\
	".\ShopWizzard.h"\
	".\StdAfx.h"\
	".\StyleTempl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\NeuesLayoutDlg.cpp
DEP_CPP_NEUES=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\NeuesLayoutDlg.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\newdlg.cpp
DEP_CPP_NEWDL=\
	".\htmleditor\newdlg.h"\
	
NODEP_CPP_NEWDL=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\NewShop_Erw2.cpp
DEP_CPP_NEWSH=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\NewShop_Erw2.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\nudge.cpp
DEP_CPP_NUDGE=\
	".\htmleditor\nudge.h"\
	
NODEP_CPP_NUDGE=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\od_bulkset.cpp
DEP_CPP_OD_BU=\
	".\od_bulkset.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\od_catsets.cpp
DEP_CPP_OD_CA=\
	".\od_catsets.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\od_tabattrib_art.cpp
DEP_CPP_OD_TA=\
	".\Admin.h"\
	".\CatObj.h"\
	".\DynDialogEx.h"\
	".\DynDialogItemEx.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\od_tabattrib_art.h"\
	".\od_tabselect.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\od_tabselect.cpp
DEP_CPP_OD_TAB=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\DoImport.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\od_bulkset.h"\
	".\od_catsets.h"\
	".\od_tabattrib_art.h"\
	".\od_tabselect.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\od_tabselect_subcat.cpp
DEP_CPP_OD_TABS=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\DoImport.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\od_bulkset.h"\
	".\od_catsets.h"\
	".\od_tabattrib_art.h"\
	".\od_tabselect_subcat.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\od_tabselect_user.cpp
DEP_CPP_OD_TABSE=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\DoImport.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\od_bulkset.h"\
	".\od_catsets.h"\
	".\od_tabattrib_art.h"\
	".\od_tabselect_user.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\optfiltr.cpp
DEP_CPP_OPTFI=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\optfiltr.h"\
	".\istool.h"\
	
NODEP_CPP_OPTFI=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\optglyph.cpp
DEP_CPP_OPTGL=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\optglyph.h"\
	".\istool.h"\
	
NODEP_CPP_OPTGL=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OptionPage1.cpp
DEP_CPP_OPTIO=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\Db.h"\
	".\DirDialog.h"\
	".\FileDialogs.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\od_bulkset.h"\
	".\od_catsets.h"\
	".\OptionPage1.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OptionTree.cpp
DEP_CPP_OPTION=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\Db.h"\
	".\DbOptions.h"\
	".\EinstAnwend.h"\
	".\FlatHeaderCtrl.h"\
	".\FtpOption1.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\OptionPage1.h"\
	".\OptionTree.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\optmisc.cpp
DEP_CPP_OPTMI=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\optmisc.h"\
	".\istool.h"\
	
NODEP_CPP_OPTMI=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\optuiact.cpp
DEP_CPP_OPTUI=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\optuiact.h"\
	".\istool.h"\
	
NODEP_CPP_OPTUI=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderDlg.cpp
DEP_CPP_ORDER=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\OrderDlg.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderItemInfo.cpp
DEP_CPP_ORDERI=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\OrderItemInfo.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderLieferzonePg.cpp
DEP_CPP_ORDERL=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\OrderLieferzonePg.h"\
	".\OrderLZDlg.h"\
	".\OrderZAAusw.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderLieferzonePg.h
# End Source File
# Begin Source File

SOURCE=.\OrderLZAusw.cpp
DEP_CPP_ORDERLZ=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\OrderLZAusw.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderLZDlg.cpp
DEP_CPP_ORDERLZD=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\OrderLZDlg.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderMailPg.cpp
DEP_CPP_ORDERM=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\OrderMailPg.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderProp.cpp
DEP_CPP_ORDERP=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\OrderLieferzonePg.h"\
	".\OrderMailPg.h"\
	".\OrderProp.h"\
	".\OrderUstPg.h"\
	".\OrderZahlungskPg.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderUstPg.cpp
DEP_CPP_ORDERU=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\OrderUstPg.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderZAAusw.cpp
DEP_CPP_ORDERZ=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\OrderZAAusw.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderZahlungskPg.cpp
DEP_CPP_ORDERZA=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\OrderLZAusw.h"\
	".\OrderZahlungskPg.h"\
	".\OrderZKDlg.h"\
	".\OrderZkId.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderZKDlg.cpp
DEP_CPP_ORDERZK=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\OrderZKDlg.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\OrderZkId.cpp
DEP_CPP_ORDERZKI=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\OrderZkId.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\PageDlg.cpp
DEP_CPP_PAGED=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\PageDlg.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\PageDlgSub.cpp
DEP_CPP_PAGEDL=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\PageDlgSub.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\PageInfo.cpp
DEP_CPP_PAGEI=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\PageInfo.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\PageNew.cpp
DEP_CPP_PAGEN=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\PageNew.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\PagePreviewWnd.cpp
DEP_CPP_PAGEP=\
	".\CatObj.h"\
	".\PagePreviewWnd.h"\
	".\PageSPage1.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\PageSheet.cpp
DEP_CPP_PAGES=\
	".\CatObj.h"\
	".\PagePreviewWnd.h"\
	".\PageSheet.h"\
	".\PageSPage1.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\PageSPage1.cpp
DEP_CPP_PAGESP=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\PagePreviewWnd.h"\
	".\PageSheet.h"\
	".\PageSPage1.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\PreviewFileDlg.cpp
DEP_CPP_PREVI=\
	".\Dib.h"\
	".\DIBStatic.h"\
	".\PreviewFileDlg.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ProgDlg.cpp
DEP_CPP_PROGD=\
	".\ProgDlg.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Projekteigenschaften.cpp
DEP_CPP_PROJE=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Projekteigenschaften.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ProjLogoDlg.cpp
DEP_CPP_PROJL=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\ProjLogoDlg.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\PropertyPageExt.cpp
DEP_CPP_PROPE=\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\PropertyPageExt.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# Begin Source File

SOURCE=.\SBuilderDlg.cpp
DEP_CPP_SBUIL=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FtpUtils.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\HTMLView.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\ProgDlg.h"\
	".\SBuilderDlg.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Schnellansicht.cpp
DEP_CPP_SCHNE=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\HTMLView.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Schnellansicht.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SearchLayoutPg.cpp
DEP_CPP_SEARC=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\SearchLayoutPg.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SearchProp.cpp
DEP_CPP_SEARCH=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\SearchLayoutPg.h"\
	".\SearchProp.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SeiteFormularPg1.cpp
DEP_CPP_SEITE=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\SeiteFormularPg1.h"\
	".\SeiteFormularSheet.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SeiteFormularSheet.cpp
DEP_CPP_SEITEF=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\SeiteFormularPg1.h"\
	".\SeiteFormularSheet.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SendMailDlg.cpp
DEP_CPP_SENDM=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\SendMailDlg.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Shop.cpp
DEP_CPP_SHOP_=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\FlatHeaderCtrl.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ShopWizzard.cpp
DEP_CPP_SHOPW=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\ImportDlg.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\MyPropertyPage1.h"\
	".\MyPropertySheet.h"\
	".\PageDlg.h"\
	".\Shop.h"\
	".\ShopWizzard.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\StyleTempl.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\site.cpp
DEP_CPP_SITE_=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\htmleditor\crtview.h"\
	".\HTMLEditor\HTMLIncludes\TRIEDIID.h"\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	".\htmleditor\site.h"\
	".\istool.h"\
	
NODEP_CPP_SITE_=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SonderSeite5LayoutPg.cpp
DEP_CPP_SONDE=\
	".\CatObj.h"\
	".\FileDialogs.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\SonderSeite5LayoutPg.h"\
	".\StdAfx.h"\
	".\Util.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SonderSeite5Prop.cpp
DEP_CPP_SONDER=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\SonderSeite5LayoutPg.h"\
	".\SonderSeite5Prop.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Splash.cpp
DEP_CPP_SPLAS=\
	".\Splash.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Sprache.cpp
DEP_CPP_SPRAC=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\Sprache.h"\
	".\SpracheNeu.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SpracheNeu.cpp
DEP_CPP_SPRACH=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\SpracheNeu.h"\
	".\StdAfx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\StatObj.cpp
DEP_CPP_STATO=\
	".\Admin.h"\
	".\CatAttrib.h"\
	".\CatObj.h"\
	".\DatenLadenDlg.h"\
	".\Db.h"\
	".\FlatHeaderCtrl.h"\
	".\FtpUtils.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\PreviewFileDlg.h"\
	".\ProgDlg.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
DEP_CPP_STDAF=\
	".\StdAfx.h"\
	
# ADD CPP /Yc"stdafx.h"
# End Source File
# Begin Source File

SOURCE=.\StyleTempl.cpp
DEP_CPP_STYLE=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\StyleTempl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SubCatalogNeuDlg.cpp
DEP_CPP_SUBCA=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\SubCatalogNeuDlg.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SubKatItemDlg.cpp
DEP_CPP_SUBKA=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\SubKatItemDlg.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SuchenDlg.cpp
DEP_CPP_SUCHE=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\SuchenDlg.h"\
	
# End Source File
# Begin Source File

SOURCE=.\TabDlg.cpp
DEP_CPP_TABDL=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TabDlg.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\webbrowser.h"\
	".\webbrowser2.h"\
	
# End Source File
# Begin Source File

SOURCE=.\TabView.cpp
DEP_CPP_TABVI=\
	".\Admin.h"\
	".\artikeloptionenview.h"\
	".\CartProp.h"\
	".\CatObj.h"\
	".\DynDialogEx.h"\
	".\DynDialogItemEx.h"\
	".\FilesTreeCtrl.h"\
	".\FilterObj.h"\
	".\FlatHeaderCtrl.h"\
	".\FlatListCtrl.h"\
	".\FlatVListCtrl.h"\
	".\FrameDlg.h"\
	".\HaendlerProp.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\HTMLView.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\IstoolKundenListView.h"\
	".\IstoolKundenSView.h"\
	".\IstoolMView.h"\
	".\istoolrightview.h"\
	".\IstoolRVKunden.h"\
	".\istoolrvsubkat.h"\
	".\ItemExPage1.h"\
	".\ItemExSheet.h"\
	".\ItemPage1.h"\
	".\itempage2.h"\
	".\itempage3.h"\
	".\itempage4.h"\
	".\itempage5.h"\
	".\itempage6.h"\
	".\ItemSheet.h"\
	".\KundenFilterDlg.h"\
	".\KundenPage1.h"\
	".\KundenPage2.h"\
	".\KundenPage3.h"\
	".\KundenSheet.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\LoginProp.h"\
	".\MainFrm.h"\
	".\MessageProp.h"\
	".\MultiMap.h"\
	".\MultiViewSplitter.h"\
	".\OrderDlg.h"\
	".\OrderItemInfo.h"\
	".\OrderProp.h"\
	".\PageDlg.h"\
	".\PageDlgSub.h"\
	".\PageInfo.h"\
	".\PageNew.h"\
	".\PropertyPageExt.h"\
	".\Schnellansicht.h"\
	".\SearchProp.h"\
	".\SeiteFormularPg1.h"\
	".\SeiteFormularSheet.h"\
	".\Shop.h"\
	".\SonderSeite5Prop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\StyleTempl.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\viewtabelem.h"\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	".\VpeListCtrl.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\tagmenu.cpp
DEP_CPP_TAGME=\
	".\htmleditor\tagmenu.h"\
	
NODEP_CPP_TAGME=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\TextObj.cpp
DEP_CPP_TEXTO=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	
# End Source File
# Begin Source File

SOURCE=.\htmleditor\trifiltr.cpp
DEP_CPP_TRIFI=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtview.h"\
	".\HTMLEditor\HTMLIncludes\triedit.h"\
	".\htmleditor\site.h"\
	
NODEP_CPP_TRIFI=\
	".\htmleditor\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Util.cpp
DEP_CPP_UTIL_=\
	".\Admin.h"\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\istoolDoc.h"\
	".\MD5Checksum.h"\
	".\MultiMap.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TextObj.h"\
	".\Util.h"\
	".\viewtab.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\viewtab.cpp
DEP_CPP_VIEWT=\
	".\StdAfx.h"\
	".\viewtab.h"\
	".\viewtabelem.h"\
	
# End Source File
# Begin Source File

SOURCE=.\viewtabelem.cpp
DEP_CPP_VIEWTA=\
	".\StdAfx.h"\
	".\viewtabelem.h"\
	
# End Source File
# Begin Source File

SOURCE=.\VorlagenVerz.cpp
DEP_CPP_VORLA=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\VorlagenVerz.h"\
	
# End Source File
# Begin Source File

SOURCE=.\VpeListCtrl.cpp
DEP_CPP_VPELI=\
	".\FileDialogs.h"\
	".\StdAfx.h"\
	".\VpeListCtrl.h"\
	
# End Source File
# Begin Source File

SOURCE=.\WaehrungDlg.cpp
DEP_CPP_WAEHR=\
	".\CatObj.h"\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\Shop.h"\
	".\StdAfx.h"\
	".\Util.h"\
	".\WaehrungDlg.h"\
	
# End Source File
# Begin Source File

SOURCE=.\webbrowser.cpp
DEP_CPP_WEBBR=\
	".\StdAfx.h"\
	".\webbrowser.h"\
	
# End Source File
# Begin Source File

SOURCE=.\webbrowser2.cpp
DEP_CPP_WEBBRO=\
	".\StdAfx.h"\
	".\webbrowser2.h"\
	
# End Source File
# Begin Source File

SOURCE=.\WebIndexDlg.cpp
DEP_CPP_WEBIN=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\WebIndexDlg.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ZeitBereichDlg.cpp
DEP_CPP_ZEITB=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\StdAfx.h"\
	".\ZeitBereichDlg.h"\
	
# End Source File
# End Group
# Begin Group "Header-Dateien"

# PROP Default_Filter "h;hpp;hxx;hm;inl;fi;fd"
# Begin Source File

SOURCE=.\Admin.h
# End Source File
# Begin Source File

SOURCE=.\AdmUser.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\align.h
# End Source File
# Begin Source File

SOURCE=.\artikeloptionenview.h
# End Source File
# Begin Source File

SOURCE=.\BddDlg.h
# End Source File
# Begin Source File

SOURCE=.\BddExDlg.h
# End Source File
# Begin Source File

SOURCE=.\BddUsrDlg.h
# End Source File
# Begin Source File

SOURCE=.\CartLayoutPg.h
# End Source File
# Begin Source File

SOURCE=.\CartProp.h
# End Source File
# Begin Source File

SOURCE=.\CatAttrib.h
# End Source File
# Begin Source File

SOURCE=.\CatObj.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\childfrm.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\colorlis.h
# End Source File
# Begin Source File

SOURCE=.\CopyFilesContinue.h
# End Source File
# Begin Source File

SOURCE=.\CopyfilesDlg.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\CRTDOC.H
# End Source File
# Begin Source File

SOURCE=.\htmleditor\crtopt.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\crtview.h
# End Source File
# Begin Source File

SOURCE=.\DatenbankErstellen1.h
# End Source File
# Begin Source File

SOURCE=.\DatenLadenDlg.h
# End Source File
# Begin Source File

SOURCE=.\Db.h
# End Source File
# Begin Source File

SOURCE=.\DbOptions.h
# End Source File
# Begin Source File

SOURCE=.\DbReplication.h
# End Source File
# Begin Source File

SOURCE=.\DBStatusDlg.h
# End Source File
# Begin Source File

SOURCE=.\Dib.h
# End Source File
# Begin Source File

SOURCE=.\DIBStatic.h
# End Source File
# Begin Source File

SOURCE=.\DirDialog.h
# End Source File
# Begin Source File

SOURCE=.\DlgMessageEx.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\docevent.h
# End Source File
# Begin Source File

SOURCE=.\DoImport.h
# End Source File
# Begin Source File

SOURCE=.\DynDialogEx.h
# End Source File
# Begin Source File

SOURCE=.\DynDialogItemEx.h
# End Source File
# Begin Source File

SOURCE=.\EditList.h
# End Source File
# Begin Source File

SOURCE=.\EinstAnwend.h
# End Source File
# Begin Source File

SOURCE=.\FileDialogs.h
# End Source File
# Begin Source File

SOURCE=.\FileImport.h
# End Source File
# Begin Source File

SOURCE=.\FilePropsDlg.h
# End Source File
# Begin Source File

SOURCE=.\FilesMView.h
# End Source File
# Begin Source File

SOURCE=.\FilesTreeCtrl.h
# End Source File
# Begin Source File

SOURCE=.\FilterObj.h
# End Source File
# Begin Source File

SOURCE=.\FlatHeaderCtrl.h
# End Source File
# Begin Source File

SOURCE=.\FlatHeaderFiledsDlg.h
# End Source File
# Begin Source File

SOURCE=.\FlatListCtrl.h
# End Source File
# Begin Source File

SOURCE=.\FlatVListCtrl.h
# End Source File
# Begin Source File

SOURCE=.\FrameDlg.h
# End Source File
# Begin Source File

SOURCE=.\FtpOption1.h
# End Source File
# Begin Source File

SOURCE=.\FtpTest.h
# End Source File
# Begin Source File

SOURCE=.\ftptrctl.h
# End Source File
# Begin Source File

SOURCE=.\FtpUtils.h
# End Source File
# Begin Source File

SOURCE=.\GetFiles.h
# End Source File
# Begin Source File

SOURCE=.\HaendlerErw.h
# End Source File
# Begin Source File

SOURCE=.\HaendlerImpressumPg.h
# End Source File
# Begin Source File

SOURCE=.\HaendlerMinderPg.h
# End Source File
# Begin Source File

SOURCE=.\HaendlerProp.h
# End Source File
# Begin Source File

SOURCE=.\HaendlerRabattPg.h
# End Source File
# Begin Source File

SOURCE=.\HaendlerVersandPg.h
# End Source File
# Begin Source File

SOURCE=.\HaendlerZahlartAusw1.h
# End Source File
# Begin Source File

SOURCE=.\HTMLView.h
# End Source File
# Begin Source File

SOURCE=.\ImportDlg.h
# End Source File
# Begin Source File

SOURCE=.\InsertFileDlg.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\inshtml.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\insscrpt.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\instable.h
# End Source File
# Begin Source File

SOURCE=.\IsFileDlg.h
# End Source File
# Begin Source File

SOURCE=.\istool.h
# End Source File
# Begin Source File

SOURCE=.\IstoolAuftrListView.h
# End Source File
# Begin Source File

SOURCE=.\IstoolAuftrSView.h
# End Source File
# Begin Source File

SOURCE=.\istoolDoc.h
# End Source File
# Begin Source File

SOURCE=.\IstoolKundenAuftrListView.h
# End Source File
# Begin Source File

SOURCE=.\IstoolKundenListView.h
# End Source File
# Begin Source File

SOURCE=.\IstoolKundenSView.h
# End Source File
# Begin Source File

SOURCE=.\IstoolMidFrame.h
# End Source File
# Begin Source File

SOURCE=.\IstoolMView.h
# End Source File
# Begin Source File

SOURCE=.\istoolrightview.h
# End Source File
# Begin Source File

SOURCE=.\IstoolRVKunden.h
# End Source File
# Begin Source File

SOURCE=.\istoolrvsubkat.h
# End Source File
# Begin Source File

SOURCE=.\ItemDlg.h
# End Source File
# Begin Source File

SOURCE=.\ItemExPage1.h
# End Source File
# Begin Source File

SOURCE=.\ItemExSheet.h
# End Source File
# Begin Source File

SOURCE=.\ItemPage1.h
# End Source File
# Begin Source File

SOURCE=.\itempage2.h
# End Source File
# Begin Source File

SOURCE=.\itempage3.h
# End Source File
# Begin Source File

SOURCE=.\itempage4.h
# End Source File
# Begin Source File

SOURCE=.\itempage5.h
# End Source File
# Begin Source File

SOURCE=.\itempage6.h
# End Source File
# Begin Source File

SOURCE=.\ItemSheet.h
# End Source File
# Begin Source File

SOURCE=.\ItemVarDlg.h
# End Source File
# Begin Source File

SOURCE=.\KundenFilterDlg.h
# End Source File
# Begin Source File

SOURCE=.\KundenPage1.h
# End Source File
# Begin Source File

SOURCE=.\KundenPage2.h
# End Source File
# Begin Source File

SOURCE=.\KundenPage3.h
# End Source File
# Begin Source File

SOURCE=.\KundenSheet.h
# End Source File
# Begin Source File

SOURCE=.\LBSpinButtonCtrl.h
# End Source File
# Begin Source File

SOURCE=.\LBTabCtrl.h
# End Source File
# Begin Source File

SOURCE=.\LizenzDlg.h
# End Source File
# Begin Source File

SOURCE=.\LizenzInfoDlg.h
# End Source File
# Begin Source File

SOURCE=.\LizenzInfoDlg2.h
# End Source File
# Begin Source File

SOURCE=.\LoginLayoutPg.h
# End Source File
# Begin Source File

SOURCE=.\LoginProp.h
# End Source File
# Begin Source File

SOURCE=.\MainFrm.h
# End Source File
# Begin Source File

SOURCE=.\MD5Checksum.h
# End Source File
# Begin Source File

SOURCE=.\MD5ChecksumDefines.h
# End Source File
# Begin Source File

SOURCE=.\MessageLayoutPg.h
# End Source File
# Begin Source File

SOURCE=.\MessageProp.h
# End Source File
# Begin Source File

SOURCE=.\MultiMap.h
# End Source File
# Begin Source File

SOURCE=.\MultiViewSplitter.h
# End Source File
# Begin Source File

SOURCE=.\MyPropertyPage1.h
# End Source File
# Begin Source File

SOURCE=.\MyPropertySheet.h
# End Source File
# Begin Source File

SOURCE=.\NeuesLayoutDlg.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\newdlg.h
# End Source File
# Begin Source File

SOURCE=.\NewShop_Erw2.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\nudge.h
# End Source File
# Begin Source File

SOURCE=.\od_bulkset.h
# End Source File
# Begin Source File

SOURCE=.\od_catsets.h
# End Source File
# Begin Source File

SOURCE=.\od_tabattrib_art.h
# End Source File
# Begin Source File

SOURCE=.\od_tabselect.h
# End Source File
# Begin Source File

SOURCE=.\od_tabselect_subcat.h
# End Source File
# Begin Source File

SOURCE=.\od_tabselect_user.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\optfiltr.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\optglyph.h
# End Source File
# Begin Source File

SOURCE=.\OptionPage1.h
# End Source File
# Begin Source File

SOURCE=.\OptionTree.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\optmisc.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\optuiact.h
# End Source File
# Begin Source File

SOURCE=.\OrderDlg.h
# End Source File
# Begin Source File

SOURCE=.\OrderHaendlerPg.h
# End Source File
# Begin Source File

SOURCE=.\OrderItemInfo.h
# End Source File
# Begin Source File

SOURCE=.\OrderLZAusw.h
# End Source File
# Begin Source File

SOURCE=.\OrderLZDlg.h
# End Source File
# Begin Source File

SOURCE=.\OrderMailPg.h
# End Source File
# Begin Source File

SOURCE=.\OrderProp.h
# End Source File
# Begin Source File

SOURCE=.\OrderUstPg.h
# End Source File
# Begin Source File

SOURCE=.\OrderZAAusw.h
# End Source File
# Begin Source File

SOURCE=.\OrderZahlungskPg.h
# End Source File
# Begin Source File

SOURCE=.\OrderZKDlg.h
# End Source File
# Begin Source File

SOURCE=.\OrderZkId.h
# End Source File
# Begin Source File

SOURCE=.\PageDlg.h
# End Source File
# Begin Source File

SOURCE=.\PageDlgSub.h
# End Source File
# Begin Source File

SOURCE=.\PageInfo.h
# End Source File
# Begin Source File

SOURCE=.\PageNew.h
# End Source File
# Begin Source File

SOURCE=.\PagePreviewWnd.h
# End Source File
# Begin Source File

SOURCE=.\PageSheet.h
# End Source File
# Begin Source File

SOURCE=.\PageSPage1.h
# End Source File
# Begin Source File

SOURCE=.\PreviewFileDlg.h
# End Source File
# Begin Source File

SOURCE=.\ProgDlg.h
# End Source File
# Begin Source File

SOURCE=.\Projekteigenschaften.h
# End Source File
# Begin Source File

SOURCE=.\ProjLogoDlg.h
# End Source File
# Begin Source File

SOURCE=.\PropertyPageExt.h
# End Source File
# Begin Source File

SOURCE=.\resource.h
# End Source File
# Begin Source File

SOURCE=.\SBuilderDlg.h
# End Source File
# Begin Source File

SOURCE=.\Schnellansicht.h
# End Source File
# Begin Source File

SOURCE=.\SearchLayoutPg.h
# End Source File
# Begin Source File

SOURCE=.\SearchProp.h
# End Source File
# Begin Source File

SOURCE=.\SeiteFormularPg1.h
# End Source File
# Begin Source File

SOURCE=.\SeiteFormularSheet.h
# End Source File
# Begin Source File

SOURCE=.\SendMailDlg.h
# End Source File
# Begin Source File

SOURCE=.\Shop.h
# End Source File
# Begin Source File

SOURCE=.\ShopWizzard.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\site.h
# End Source File
# Begin Source File

SOURCE=.\SonderSeite5LayoutPg.h
# End Source File
# Begin Source File

SOURCE=.\SonderSeite5Prop.h
# End Source File
# Begin Source File

SOURCE=.\Splash.h
# End Source File
# Begin Source File

SOURCE=.\Sprache.h
# End Source File
# Begin Source File

SOURCE=.\SpracheNeu.h
# End Source File
# Begin Source File

SOURCE=.\StatObj.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\StyleTempl.h
# End Source File
# Begin Source File

SOURCE=.\SubCatalogNeuDlg.h
# End Source File
# Begin Source File

SOURCE=.\SubKatItemDlg.h
# End Source File
# Begin Source File

SOURCE=.\SuchenDlg.h
# End Source File
# Begin Source File

SOURCE=.\TabDlg.h
# End Source File
# Begin Source File

SOURCE=.\TabView.h
# End Source File
# Begin Source File

SOURCE=.\htmleditor\tagmenu.h
# End Source File
# Begin Source File

SOURCE=.\TextObj.h
# End Source File
# Begin Source File

SOURCE=.\Util.h
# End Source File
# Begin Source File

SOURCE=.\viewtab.h
# End Source File
# Begin Source File

SOURCE=.\viewtabelem.h
# End Source File
# Begin Source File

SOURCE=.\VorlagenVerz.h
# End Source File
# Begin Source File

SOURCE=.\VpeListCtrl.h
# End Source File
# Begin Source File

SOURCE=.\WaehrungDlg.h
# End Source File
# Begin Source File

SOURCE=.\webbrowser.h
# End Source File
# Begin Source File

SOURCE=.\webbrowser2.h
# End Source File
# Begin Source File

SOURCE=.\WebIndexDlg.h
# End Source File
# Begin Source File

SOURCE=.\ZeitBereichDlg.h
# End Source File
# End Group
# Begin Group "Ressourcendateien"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;cnt;rtf;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\BildFormSeite.bmp
# End Source File
# Begin Source File

SOURCE=..\res\BildFormSeite.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BildInfoSeite.bmp
# End Source File
# Begin Source File

SOURCE=..\res\BildInfoSeite.bmp
# End Source File
# Begin Source File

SOURCE=.\htmleditor\res\bitmap1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap10.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap9.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmapfo.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bm_artik.bmp
# End Source File
# Begin Source File

SOURCE=.\htmleditor\res\bmp00001.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00001.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00002.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00003.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00004.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00005.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00006.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00007.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00008.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00009.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00015.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cur00001.cur
# End Source File
# Begin Source File

SOURCE=.\res\cursor1.cur
# End Source File
# Begin Source File

SOURCE=.\res\cursor1farbe.cur
# End Source File
# Begin Source File

SOURCE=.\res\cursor2.cur
# End Source File
# Begin Source File

SOURCE=.\res\datenlad.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ddd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\edit.bmp
# End Source File
# Begin Source File

SOURCE=.\res\exttoolb.bmp
# End Source File
# Begin Source File

SOURCE=".\res\ibos-2.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\ibos-3.bmp"
# End Source File
# Begin Source File

SOURCE=.\res\imagelis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\imagelist.bmp
# End Source File
# Begin Source File

SOURCE=.\res\imagesta.bmp
# End Source File
# Begin Source File

SOURCE=".\res\info-spe.bmp"
# End Source File
# Begin Source File

SOURCE=.\res\istool.ico
# End Source File
# Begin Source File

SOURCE=.\res\istool.rc2
# End Source File
# Begin Source File

SOURCE=.\res\istoolDoc.ico
# End Source File
# Begin Source File

SOURCE=.\res\lasche1_active.bmp
# End Source File
# Begin Source File

SOURCE=.\res\lasche1_dis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\lasche1_normal.bmp
# End Source File
# Begin Source File

SOURCE=.\res\logo20.bmp
# End Source File
# Begin Source File

SOURCE=".\res\n - I15.ico"
# End Source File
# Begin Source File

SOURCE=.\res\next.bmp
# End Source File
# Begin Source File

SOURCE=.\res\next1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\next2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\next3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\next4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\next5.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pindown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pinup.bmp
# End Source File
# Begin Source File

SOURCE=.\res\prev.bmp
# End Source File
# Begin Source File

SOURCE=.\res\prev1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\prev2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shop2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sorry.bmp
# End Source File
# Begin Source File

SOURCE=".\res\splash2-0.bmp"
# End Source File
# Begin Source File

SOURCE=.\res\spv1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\stift.bmp
# End Source File
# Begin Source File

SOURCE=.\htmleditor\res\toolbar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Toolbar.bmp
# End Source File
# Begin Source File

SOURCE=.\htmleditor\res\toolbar1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\toolbar1.bmp
# End Source File
# Begin Source File

SOURCE=.\htmleditor\res\toolbar2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\toolbarext.bmp
# End Source File
# Begin Source File

SOURCE=.\res\treeimagelist.bmp
# End Source File
# Begin Source File

SOURCE=.\res\V100.bmp
# End Source File
# Begin Source File

SOURCE=.\res\v200.bmp
# End Source File
# Begin Source File

SOURCE=.\res\varlist1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\vpebitma.bmp
# End Source File
# Begin Source File

SOURCE=.\res\zuweisen.bmp
# End Source File
# End Group
# Begin Group "VisualForms"

# PROP Default_Filter "*.*"
# Begin Source File

SOURCE=.\visualforms\ExtToolBar.cpp
DEP_CPP_EXTTO=\
	".\visualforms\ExtToolBar.h"\
	".\visualforms\stdafx.h"\
	
# End Source File
# Begin Source File

SOURCE=.\visualforms\ExtToolBar.h
# End Source File
# Begin Source File

SOURCE=.\visualforms\inputbox.cpp
DEP_CPP_INPUT=\
	".\htmleditor\colorlis.h"\
	".\htmleditor\crtopt.h"\
	".\istool.h"\
	".\visualforms\inputbox.h"\
	".\visualforms\stdafx.h"\
	
# ADD CPP /I ".."
# End Source File
# Begin Source File

SOURCE=.\visualforms\inputbox.h
# End Source File
# Begin Source File

SOURCE=.\visualforms\memdc.h
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFGraphikObj.cpp
DEP_CPP_VFGRA=\
	".\CatObj.h"\
	".\Shop.h"\
	".\visualforms\stdafx.h"\
	".\visualforms\VFGraphikObj.h"\
	
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFGraphikObj.h
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFLib.cpp
DEP_CPP_VFLIB=\
	".\CatObj.h"\
	".\visualforms\stdafx.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLib.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFLib.h
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFLine.cpp
DEP_CPP_VFLIN=\
	".\CatObj.h"\
	".\Shop.h"\
	".\visualforms\stdafx.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLib.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFLine.h
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFSeite.cpp
DEP_CPP_VFSEI=\
	".\CatObj.h"\
	".\Shop.h"\
	".\visualforms\stdafx.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLib.h"\
	".\visualforms\VFSeite.h"\
	
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFSeite.h
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFText.cpp
DEP_CPP_VFTEX=\
	".\CatObj.h"\
	".\Shop.h"\
	".\visualforms\stdafx.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLib.h"\
	".\visualforms\VFText.h"\
	
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFText.h
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFView.cpp
DEP_CPP_VFVIE=\
	".\Admin.h"\
	".\CatObj.h"\
	".\FilesTreeCtrl.h"\
	".\istoolDoc.h"\
	".\LBSpinButtonCtrl.h"\
	".\LBTabCtrl.h"\
	".\MultiMap.h"\
	".\PageDlg.h"\
	".\SeiteFormularPg1.h"\
	".\SeiteFormularSheet.h"\
	".\Shop.h"\
	".\StatObj.h"\
	".\StdAfx.h"\
	".\TabView.h"\
	".\TextObj.h"\
	".\viewtab.h"\
	".\visualforms\inputbox.h"\
	".\visualforms\memdc.h"\
	".\visualforms\stdafx.h"\
	".\visualforms\VFGraphikObj.h"\
	".\visualforms\VFLib.h"\
	".\visualforms\VFLine.h"\
	".\visualforms\VFSeite.h"\
	".\visualforms\VFText.h"\
	".\visualforms\VFView.h"\
	
# End Source File
# Begin Source File

SOURCE=.\visualforms\VFView.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\istool.dsp
# End Source File
# End Target
# End Project
# Section istool : {E3CB6DB6-BE52-11D0-8F0E-444553540000}
# 	1:17:CG_IDS_DISK_SPACE:103
# 	1:19:CG_IDS_PHYSICAL_MEM:102
# 	1:25:CG_IDS_DISK_SPACE_UNAVAIL:104
# 	2:10:SysInfoKey:1234
# End Section
# Section istool : {7FF19DC0-D9B3-11CF-8E74-00A0C90F26F8}
# 	2:5:Class:CCommonDialog1
# 	2:10:HeaderFile:commondialog.h
# 	2:8:ImplFile:commondialog.cpp
# End Section
# Section istool : {00000000-0001-0000-0000-000000000000}
# 	1:10:IDB_SPLASH:105
# 	2:21:SplashScreenInsertKey:4.0
# End Section
# Section istool : {F9043C85-F6F2-101A-A3C9-08002B2F49FB}
# 	2:21:DefaultSinkHeaderFile:commondialog.h
# 	2:16:DefaultSinkClass:CCommonDialog1
# End Section
# Section istool : {4C599243-6926-101B-9992-00000B65C6F9}
# 	2:5:Class:CImage
# 	2:10:HeaderFile:image.h
# 	2:8:ImplFile:image.cpp
# End Section
# Section istool : {C1A8AF25-1257-101B-8FB0-0020AF039CA3}
# 	2:21:DefaultSinkHeaderFile:mci.h
# 	2:16:DefaultSinkClass:Cmci
# End Section
# Section istool : {7BF80981-BF32-101A-8BBB-00AA00300CAB}
# 	2:5:Class:CPicture
# 	2:10:HeaderFile:picture.h
# 	2:8:ImplFile:picture.cpp
# End Section
# Section istool : {EAB22AC3-30C1-11CF-A7EB-0000C05BAE0B}
# 	2:21:DefaultSinkHeaderFile:webbrowser.h
# 	2:16:DefaultSinkClass:CWebBrowser
# End Section
# Section istool : {4C599241-6926-101B-9992-00000B65C6F9}
# 	2:21:DefaultSinkHeaderFile:image.h
# 	2:16:DefaultSinkClass:CImage
# End Section
# Section istool : {EAB22AC1-30C1-11CF-A7EB-0000C05BAE0B}
# 	2:5:Class:CWebBrowser
# 	2:10:HeaderFile:webbrowser.h
# 	2:8:ImplFile:webbrowser.cpp
# End Section
# Section istool : {B7ABC220-DF71-11CF-8E74-00A0C90F26F8}
# 	2:5:Class:Cmci
# 	2:10:HeaderFile:mci.h
# 	2:8:ImplFile:mci.cpp
# End Section
