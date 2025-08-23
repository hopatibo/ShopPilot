
This is the source code for spilot.exe and iboshop.cgi.
ShopPilot is a windows based devlopment cockpit for a online-shop.
You can create templates, administration of customer and orders, products and pages etc.

The perl scipts (iboshop.cgi and others) are created by spilot.exe if you want to publish the shop. 

You can start a local Webserver for staging.

If everything is fine you can deploy the produchtion server (a public webserver).
All files are tranferd via (s)ftp. The database is created or updated.
You can read the orders form time to time. 

Prerequisites
Visual Studio 2022 with C++ and MFC


istool.h
    This is the main header file for the application.  It includes other
    project specific headers (including Resource.h) and declares the
    CIstoolApp application class.

istool.cpp
    This is the main application source file that contains the application
    class CIstoolApp.

istool.rc
    This is a listing of all of the Microsoft Windows resources that the
    program uses.  It includes the icons, bitmaps, and cursors that are stored
    in the RES subdirectory.  This file can be directly edited in Microsoft
	Developer Studio.

res\istool.ico
    This is an icon file, which is used as the application's icon.  This
    icon is included by the main resource file istool.rc.

res\istool.rc2
    This file contains resources that are not edited by Microsoft 
	Developer Studio.  You should place all resources not
	editable by the resource editor in this file.

istool.reg
    This is an example .REG file that shows you the kind of registration
    settings the framework will set for you.  You can use this as a .REG
    file to go along with your application or just delete it and rely
    on the default RegisterShellFileTypes registration.

istool.clw
    This file contains information used by ClassWizard to edit existing
    classes or add new classes.  ClassWizard also uses this file to store
    information needed to create and edit message maps and dialog data
    maps and to create prototype member functions.

/////////////////////////////////////////////////////////////////////////////

For the main frame window:

MainFrm.h, MainFrm.cpp
    These files contain the frame class CMainFrame, which is derived from
    CFrameWnd and controls all SDI frame features.

res\Toolbar.bmp
    This bitmap file is used to create tiled images for the toolbar.
    The initial toolbar and status bar are constructed in the
    CMainFrame class.  Edit this toolbar bitmap along with the
    array in MainFrm.cpp to add more toolbar buttons.

/////////////////////////////////////////////////////////////////////////////

AppWizard creates one document type and one view:

istoolDoc.h, istoolDoc.cpp - the document
    These files contain your CIstoolDoc class.  Edit these files to
    add your special document data and to implement file saving and loading
    (via CIstoolDoc::Serialize).

istoolView.h, istoolView.cpp - the view of the document
    These files contain your CIstoolView class.
    CIstoolView objects are used to view CIstoolDoc objects.



/////////////////////////////////////////////////////////////////////////////
Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named istool.pch and a precompiled types file named StdAfx.obj.

Resource.h
    This is the standard header file, which defines new resource IDs.
    Microsoft Developer Studio reads and updates this file.

/////////////////////////////////////////////////////////////////////////////
