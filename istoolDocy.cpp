// istoolDoc.cpp : implementation of the CIstoolDoc class
//


#include "stdafx.h"
#include "istool.h"
#include "catobj.h"
#include "catattrib.h"
#include "statobj.h"
#include "VorlagenVerz.h"
#include "istoolMView.h"
#include "HTMLView.h"
#include "ShopWizzard.h"
#include "PageSheet.h"
#include "MyPropertySheet.h"
#include "MyPropertyPage1.h"
#include "InsertFileDlg.h"
#include "LizenzDlg.h"
#include "WaehrungDlg.h"
#include "EditList.h"
#include "FileImport.h"
#include "Projekteigenschaften.h"
#include "Sprache.h"
#include "shop.h"
#include "od_tabselect.h"
#include "od_tabselect_user.h"
#include "od_tabselect_subcat.h"
//#include "anwddlg.h"
//#include "optionsheet.h"
#include "optiontree.h"

#include "Neueslayoutdlg.h"
//#include "Einstsheet.h"
#include "Util.h"
#include "CopyFilesDlg.h"
#include "StyleTempl.h"
#include "DatenbankErstellen1.h"
#include "DbReplication.h"
#include "DbOptions.h"
#include <winbase.h>
#include "mainfrm.h"
#include "subcatalogneudlg.h"
#include "BddDlg.h"
#include "BddExDlg.h"
#include "BddUsrDlg.h"
#include "bddorderdlg.h"
#include "SBuilderDlg.h"
#include "pilotini.h"

#include <htmlhelp.h>          //  HTML-Workshop (Online-Hilfe)

#include "istoolDoc.h"
#include "tabview.h"
#include "VisualForms/VFView.h"
#include "VisualForms/VFText.h"

// Neu seit: HTMLEditor
#include "IstoolRightView.h"
#include "ViewTabElem.h"
#include "IstoolKundenSView.h"
#include "IstoolKundenListView.h"
#include "IstoolRVKunden.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "IstoolRVSubkat.h"
#include "FilterObj.h"
// Ende neu

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolDoc

IMPLEMENT_DYNCREATE(CIstoolDoc, CDocument)

BEGIN_MESSAGE_MAP(CIstoolDoc, CDocument)
	//{{AFX_MSG_MAP(CIstoolDoc)
	ON_COMMAND(IDC_VORLAGENVERZ, OnVorlagenverz)
	ON_COMMAND(ID_FILE_NEW, OnFileNew)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateFileSaveAs)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DELETE, OnUpdateEditDelete)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_UPDATE_COMMAND_UI(IDD_IMPORT, OnUpdateImport)
	ON_UPDATE_COMMAND_UI(IDC_VORLAGENVERZ, OnUpdateVorlagenverz)
	ON_COMMAND(ID_KURZBESCHREIBUNG, OnKurzbeschreibung)
	ON_COMMAND(ID_KATALOG, OnKatalog)
	ON_COMMAND(ID_WEBSITE, OnWebsite)
	ON_UPDATE_COMMAND_UI(ID_WEBSITE, OnUpdateWebsite)
	ON_UPDATE_COMMAND_UI(ID_KATALOG, OnUpdateKatalog)
	ON_COMMAND(ID_WEB_EINST, OnWebEinst)
	ON_UPDATE_COMMAND_UI(ID_WEB_EINST, OnUpdateWebEinst)
	ON_UPDATE_COMMAND_UI(ID_LOKALABL, OnUpdateLokalabl)
	ON_UPDATE_COMMAND_UI(ID_PROJ_DARST, OnUpdateProjDarst)
	ON_COMMAND(ID_OPTION, OnOption)
	ON_UPDATE_COMMAND_UI(ID_OPTION, OnUpdateOption)
	ON_COMMAND(ID_INTERWEBSITE, OnInterwebsite)
	ON_UPDATE_COMMAND_UI(ID_INTERWEBSITE, OnUpdateInterwebsite)
	ON_COMMAND(ID_INSERTFILE, OnInsertfile)
	ON_UPDATE_COMMAND_UI(ID_INSERTFILE, OnUpdateInsertfile)
	ON_COMMAND(IDM_NEW_STAT, OnNewStat)
	ON_UPDATE_COMMAND_UI(IDM_NEW_STAT, OnUpdateNewStat)
	ON_COMMAND(ID_H_FAQ, OnHFaq)
	ON_COMMAND(ID_H_LIZENZEINGEBEN, OnHLizenzeingeben)
	ON_COMMAND(ID_HLIZENZKEY_ANFORDERN, OnHlizenzkeyAnfordern)
	ON_UPDATE_COMMAND_UI(ID_H_LIZENZEINGEBEN, OnUpdateHLizenzeingeben)
	ON_COMMAND(IDM_DEL_STAT, OnDelStat)
	ON_UPDATE_COMMAND_UI(IDM_DEL_STAT, OnUpdateDelStat)
	ON_COMMAND(IDM_DEL_ORDER, OnDelOrder)
	ON_UPDATE_COMMAND_UI(IDM_DEL_ORDER, OnUpdateDelOrder)
	ON_COMMAND(IDM_WAEHRUNG, OnWaehrung)
	ON_UPDATE_COMMAND_UI(IDM_WAEHRUNG, OnUpdateWaehrung)
	ON_COMMAND(IDM_EDITLIST, OnEditlist)
	ON_UPDATE_COMMAND_UI(IDM_EDITLIST, OnUpdateEditlist)
	ON_COMMAND(ID_FILE_IMPORT, OnFileImport)
	ON_UPDATE_COMMAND_UI(ID_FILE_IMPORT, OnUpdateFileImport)
	ON_COMMAND(IDM_PROJEIGEN, OnProjeigen)
	ON_UPDATE_COMMAND_UI(IDM_PROJEIGEN, OnUpdateProjeigen)
	ON_COMMAND(IDM_SPRACHE, OnSprache)
	ON_UPDATE_COMMAND_UI(IDM_SPRACHE, OnUpdateSprache)
	ON_COMMAND(ID_SHOPDATEN_EXPORT_AUFTRAG, OnShopdatenExportAuftrag)
	ON_COMMAND(ID_SHOPDATEN_EXPORT_STATISTIK, OnShopdatenExportStatistik)
	ON_UPDATE_COMMAND_UI(ID_SHOPDATEN_EXPORT_AUFTRAG, OnUpdateShopdatenExportAuftrag)
	ON_UPDATE_COMMAND_UI(ID_SHOPDATEN_EXPORT_STATISTIK, OnUpdateShopdatenExportStatistik)
	ON_COMMAND(ID_DATEI_IMPORTDATENBANK_IMPORT, OnDateiImportdatenbankImport)
	ON_COMMAND(ID_DATEI_IMPORTDATENBANK_IMPORT_USER, OnDateiImportdatenbankImport_User)
	ON_UPDATE_COMMAND_UI(ID_DATEI_IMPORTDATENBANK_IMPORT, OnUpdateDateiImportdatenbankImport)
	ON_UPDATE_COMMAND_UI(ID_DATEI_IMPORTDATENBANK_IMPORT_USER, OnUpdateDateiImportdatenbankImport_User)
	ON_COMMAND(ID_DATEI_IMPORTDATENBANK_NEUEDATENQUELLE, OnDateiImportdatenbankNeuedatenquelle)
	ON_UPDATE_COMMAND_UI(ID_DATEI_IMPORTDATENBANK_NEUEDATENQUELLE, OnUpdateDateiImportdatenbankNeuedatenquelle)
	ON_COMMAND(ID_BEARBEITEN_EINSTELLUNG, OnBearbeitenEinstellung)
	ON_UPDATE_COMMAND_UI(ID_BEARBEITEN_EINSTELLUNG, OnUpdateBearbeitenEinstellung)
	ON_COMMAND(IDM_PROJEKT_LOGO, OnProjektLogo)
	ON_UPDATE_COMMAND_UI(IDM_PROJEKT_LOGO, OnUpdateProjektLogo)
	ON_COMMAND(IDM_DATEI_NEUESLAYOUT, OnDateiNeueslayout)
	ON_UPDATE_COMMAND_UI(IDM_DATEI_NEUESLAYOUT, OnUpdateDateiNeueslayout)
	ON_COMMAND(AFX_ID_ERSTELLEN_LIVE, OnIdErstellenLive)
	ON_UPDATE_COMMAND_UI(AFX_ID_ERSTELLEN_LIVE, OnUpdateIdErstellenLive)
	ON_COMMAND(ID_SHOPDATEN_EXPORT_SUCH, OnShopdatenExportSuch)
	ON_UPDATE_COMMAND_UI(ID_SHOPDATEN_EXPORT_SUCH, OnUpdateShopdatenExportSuch)
	ON_COMMAND(IDM_DEL_SEARCH, OnDelSearch)
	ON_UPDATE_COMMAND_UI(IDM_DEL_SEARCH, OnUpdateDelSearch)
	ON_UPDATE_COMMAND_UI(ID_START_BROWSER, OnUpdateStartBrowser)
	ON_COMMAND(ID_START_BROWSER, OnStartBrowser)
	ON_COMMAND(ID_ERSTELLEN_DATENBANK, OnErstellenDatenbank)
	ON_UPDATE_COMMAND_UI(ID_ERSTELLEN_DATENBANK, OnUpdateErstellenDatenbank)
	ON_COMMAND(ID_ERSTELLEN_DATENBANK_LOKAL, OnErstellenDatenbankLokal)
	ON_UPDATE_COMMAND_UI(ID_ERSTELLEN_DATENBANK_LOKAL, OnUpdateErstellenDatenbankLokal)
	ON_COMMAND(ID_DATENBANK_OPTIONEN, OnDatenbankOptionen)
	ON_UPDATE_COMMAND_UI(ID_DATENBANK_OPTIONEN, OnUpdateDatenbankOptionen)
	ON_COMMAND(ID_DATEI_SUBKATALOG_LOESCHEN, OnDateiSubkatalogLoeschen)
	ON_COMMAND(IDM_DATEI_SUBKAT_NEU, OnDateiSubkatNeu)
	ON_COMMAND(IDM_DATEI_SUBKAT_IMPORT, OnDateiSubkatImport)
	ON_UPDATE_COMMAND_UI(IDM_DATEI_SUBKAT_IMPORT, OnUpdateDateiSubkatImport)
	ON_COMMAND(IDM_PROJ_BDD_ARTIKEL, OnProjBddArtikel)
	ON_UPDATE_COMMAND_UI(IDM_PROJ_BDD_ARTIKEL, OnUpdateProjBddArtikel)
	ON_COMMAND(IDM_PROJ_BDD_SUBC_ARTIKEL, OnProjBddSubcArtikel)
	ON_UPDATE_COMMAND_UI(IDM_PROJ_BDD_SUBC_ARTIKEL, OnUpdateProjBddSubcArtikel)
	ON_COMMAND(IDM_PROJ_BDD_USER, OnProjBddUser)
	ON_UPDATE_COMMAND_UI(IDM_PROJ_BDD_USER, OnUpdateProjBddUser)
	ON_COMMAND(ID_FILE_SAVE, OnFileSave)
	ON_COMMAND(ID_FILE_SAVE_AS, OnFileSaveAs)
	ON_COMMAND(ID_DATEI_SUBKATALOG_UMBENENNE, OnDateiSubkatalogUmbenenne)
	ON_CBN_SELCHANGE(IDC_SUBKATALOG, OnSelchangeSubkatalog)
	ON_COMMAND(IDM_ERST_SBULDER, OnSBuilder)
	ON_UPDATE_COMMAND_UI(IDM_ERST_SBULDER, OnUpdateSBuilder)
	ON_COMMAND(IDM_FORMATTOOLBAR, OnViewFormatToolbar)
	ON_UPDATE_COMMAND_UI(IDM_FORMATTOOLBAR, OnUpdateViewFormatToolbar)
	ON_COMMAND(ID_VIEW_TOOLBAR, OnViewToolbar)
	ON_UPDATE_COMMAND_UI(ID_VIEW_TOOLBAR, OnUpdateViewToolbar)
	ON_COMMAND(ID_VIEW_STATUS_BAR, OnViewStatusBar)
	ON_UPDATE_COMMAND_UI(ID_VIEW_STATUS_BAR, OnUpdateViewStatusBar)
	ON_COMMAND(ID_PROJ_DARST, OnProjDarst)
	ON_UPDATE_COMMAND_UI(ID_DATEI_SUBKATALOG_LOESCHEN, OnUpdateDateiSubkatImport)
	ON_COMMAND(IDM_DATEI_SUBKAT_ALL_IMPORT, OnDateiSubkatAllImport)
	ON_UPDATE_COMMAND_UI(IDM_DATEI_SUBKAT_ALL_IMPORT, OnUpdateDateiSubkatAllImport)
	ON_COMMAND(IDM_TABS, OnTabs)
	ON_UPDATE_COMMAND_UI(IDM_TABS, OnUpdateTabs)
	ON_COMMAND(IDM_PROJ_BDD_AUFTRAG, OnProjBddAuftrag)
	ON_UPDATE_COMMAND_UI(IDM_PROJ_BDD_AUFTRAG, OnUpdateProjBddAuftrag)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CIstoolDoc construction/destruction

CMultiMap CIstoolDoc::itemmap;

CIstoolDoc::CIstoolDoc()
{
	m_DocIsOpen = FALSE;
	SEP ="!_!";
	m_shop.pist = this;
	p_liveviewpi =  NULL; //wg, initialem DeleteContens
	CStyleTempl::Init(); //Templates initialisieren
	auto_import = false;

}

CIstoolDoc::~CIstoolDoc()
{
}

BOOL CIstoolDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
	SetPathName("kein Shop geladen.ist",FALSE);
	SetTitle("kein Shop geladen");
	return TRUE;
}


UINT ThreadDoCopy(CString src, CString dest) {

	if (!CopyFile(src,dest,FALSE)) {
		int err = GetLastError();
		CString errstr;
		errstr.Format("Kann Datei nicht kopieren!\nFehler %d\nvon %s\nach %s",err,src,dest);
		AfxMessageBox(errstr);
		return 0;
	}
	return 1;
}


// pParam Zeiger auf CString
UINT ThreadMakeBackup(LPVOID pParam) {
	CString path = (LPCSTR) pParam;

	LPCTSTR pPath = path.GetBuffer(256);

	//Get File name
    LPCTSTR pT; 
 
    for (pT = pPath; *pPath; pPath = CharNext(pPath)) { 
        if ((pPath[0] == TEXT('\\') || pPath[0] == TEXT(':')) && pPath[1] && (pPath[1] != TEXT('\\'))) 
            pT = pPath + 1; 
    } 
 
	CString file = (LPCSTR) pT;
	
	//Get Dest Path
	CString dest = Cpilotini::GetSPilotProfileString("backup","dir");
	if (dest.GetLength()) {

		if(!ThreadDoCopy(path      ,dest + "\\" + file))
			return 0;
		if(!ThreadDoCopy(path + "l",dest + "\\"  + file + "l"))
			return 0;
		if(!ThreadDoCopy(path + "lo",dest + "\\" + file + "lo"))
			return 0;
		if(!ThreadDoCopy(path + "u",dest + "\\"  + file + "u"))
			return 0;
		if(!ThreadDoCopy(path + "c",dest + "\\"  + file + "c"))
			return 0;
		
	}
	return 0;
}



/////////////////////////////////////////////////////////////////////////////
// CIstoolDoc serialization

void CIstoolDoc::Serialize(CArchive& ar)
{
	CFile* fp = ar.GetFile();
	CString pathl = fp->GetFilePath() + "l";
	CString pathu = fp->GetFilePath() + "u";
	CString pathc = fp->GetFilePath() + "c";

	CFile* fpl = NULL;
	CFile* fpu = NULL;
	CFile* fpc = NULL;

	int mode,fmode;
	
	if (ar.IsStoring()) {
		mode = CArchive::store;
		fmode = CFile::modeWrite|CFile::modeCreate;
	}
	else {
		mode = CArchive::load;
		fmode = CFile::modeRead;
	}

	if (ar.IsStoring())
	{

		fpl = new CFile(pathl,fmode);
		fpu = new CFile(pathu,fmode);
		fpc = new CFile(pathc,fmode);

		CArchive arl(fpl,mode,8192*2);
		CArchive aru(fpu,mode,8192*2);
		CArchive arc(fpc,mode,8192*2);

		ar << SCHEMA; // Version

		m_shop.Serialize(ar);
		myextfiles.Serialize(ar);

		// Serialisierung der VisualForms-Daten
		m_VisualFormsSeiten.Serialize(ar);
		m_VisualFormsLinien.Serialize(ar);
		m_VisualFormsTexte.Serialize(ar);

		mysubcatalogs.Serialize(ar);

		mypages.Serialize(arc);
		myitems.Serialize(arc);
		myframes.Serialize(arc);
		myalists.Serialize(arc);
		mysubitems.Serialize(arc);
		myhaendlerlist.Serialize(arc);

		CDelItem::mydellist.Serialize(arc);
		CDelSItem::mydellist.Serialize(arc);
		CDelSItemEx::mydellist.Serialize(arc);
		CDelPage::mydellist.Serialize(arc);
		CDelHaendler::mydellist.Serialize(arc);
		CDelHaendlerAufschlag::mydellist.Serialize(arc);
		CDelAufschlag::mydellist.Serialize(arc);
		CDelItemEx::mydellist.Serialize(arc);
		CDelPageEx::mydellist.Serialize(arc);
		CDelOrderItem::mydellist.Serialize(arc);

		//Benutzerdefinierte Daten
		m_pMListView->saveListHeader(); //aktualisieren
		CItem::extra_attrib_name.Serialize(arc);		
		CItemEx::extra_attrib_name.Serialize(arc);		
		//Zahlung und Versandkosten
		myaufschlaglist.Serialize(arc);
		myzonenlist.Serialize(arc);

		myforms.Serialize(arc);

		//alle User Objekte nach aru
		myuserlist.Serialize(aru);
		CDelUser::mydellist.Serialize(aru);
		CUserData::extra_attrib_name.Serialize(aru);
		mykfilter.Serialize(aru);

		//alle Stat Objekte nach arl
		mystats.Serialize(arl);
	}
	else
	{
	
	int nVersion = ar.GetObjectSchema();
	if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;

	CFileStatus x; //testen ob Datei vorhanden ist
	if (!CFile::GetStatus(pathc,x)) { // alte version
			mypages.Serialize(ar);
			myitems.Serialize(ar);
			myframes.Serialize(ar);
			if (DOCVER >= 10) {
				myalists.Serialize(ar);
			}
			m_shop.Serialize(ar);
			if (DOCVER >= 7) {
				myextfiles.Serialize(ar);
			}
			if (DOCVER >= 8) {
				mystats.Serialize(ar);
			}
			if (DOCVER >= 15) {
				mysubitems.Serialize(ar);
			}
			if ((DOCVER >= 16) &&
				(DOCVER <= 144))
			{
				myuserlist.Serialize(ar);
			} 
			if (DOCVER >= 100) {
				myhaendlerlist.Serialize(ar);
				CDelItem::mydellist.Serialize(ar);
				CDelSItem::mydellist.Serialize(ar);
				if (DOCVER >= 128 ){
					CDelSItemEx::mydellist.Serialize(ar);
				}
				CDelPage::mydellist.Serialize(ar);
			} 
			if ((DOCVER >= 103) && (DOCVER <= 144)) {
				CDelUser::mydellist.Serialize(ar);
			}
			if (DOCVER >= 103) {
				CDelHaendler::mydellist.Serialize(ar);
			}
			if (DOCVER >= 130) {
				CDelHaendlerAufschlag::mydellist.Serialize(ar);
				CDelAufschlag::mydellist.Serialize(ar);
			}
			if (DOCVER >= 104) {
				mysubcatalogs.Serialize(ar);
			}
			if (DOCVER >= 105) {
				CDelItemEx::mydellist.Serialize(ar);
				CDelPageEx::mydellist.Serialize(ar);
			}
			// Benutzerdefinierte Daten
			if (DOCVER >= 120) {
				CItem::extra_attrib_name.Serialize(ar);		
				CItemEx::extra_attrib_name.Serialize(ar);		
			}

			// Versand oder Zahlungskosten
			if (DOCVER >= 121 ){
				myaufschlaglist.Serialize(ar);
			}
			if ((DOCVER >= 122 )  && (DOCVER <= 144)) {
				CUserData::extra_attrib_name.Serialize(ar);		
			}

			
			//Formulare
			if (DOCVER >= 134 ){
				myforms.Serialize(ar);
			}

			// VisualForms Daten
			if (DOCVER >= 137 ){
				m_VisualFormsSeiten.Serialize(ar);
				m_VisualFormsLinien.Serialize(ar);
			}
			
			// VisualForms mit Texten
			if (DOCVER >= 138 )
				m_VisualFormsTexte.Serialize(ar);

		}
		else { //neue Verison 2.0
			fpl = new CFile(pathl,fmode);
			fpu = new CFile(pathu,fmode);
			fpc = new CFile(pathc,fmode);

			CArchive arl(fpl,mode,8192*2);
			CArchive aru(fpu,mode,8192*2);
			CArchive arc(fpc,mode,8192*2);

			int schema;  //Version
			ar >> schema;
			DOCVER = schema;	

			m_shop.Serialize(ar);
			myextfiles.Serialize(ar);

			// Serialisierung der VisualForms-Daten
			m_VisualFormsSeiten.Serialize(ar);
			m_VisualFormsLinien.Serialize(ar);
			m_VisualFormsTexte.Serialize(ar);

			mysubcatalogs.Serialize(ar);
			//Benutzerdefinierte Daten
			m_pMListView->saveListHeader();


			mypages.Serialize(arc);
			myitems.Serialize(arc);
			myframes.Serialize(arc);
			myalists.Serialize(arc);
			mysubitems.Serialize(arc);
			myhaendlerlist.Serialize(arc);

			CDelItem::mydellist.Serialize(arc);
			CDelSItem::mydellist.Serialize(arc);
			CDelSItemEx::mydellist.Serialize(arc);
			CDelPage::mydellist.Serialize(arc);
			CDelHaendler::mydellist.Serialize(arc);
			CDelHaendlerAufschlag::mydellist.Serialize(arc);
			CDelAufschlag::mydellist.Serialize(arc);
			CDelItemEx::mydellist.Serialize(arc);
			CDelPageEx::mydellist.Serialize(arc);
			if (DOCVER >= 150 ){
				CDelOrderItem::mydellist.Serialize(arc);
			}
			CItem::extra_attrib_name.Serialize(arc);
			CItemEx::extra_attrib_name.Serialize(arc);
			
			//Zahlung und Versandkosten
			myaufschlaglist.Serialize(arc);

			// Lieferzonen
			if (DOCVER >= 149 ){
				myzonenlist.Serialize(arc);
			}

			myforms.Serialize(arc);

			//alle User Objekte von aru
			myuserlist.Serialize(aru);
			CDelUser::mydellist.Serialize(aru);
			CUserData::extra_attrib_name.Serialize(aru);

			mykfilter.Serialize(aru);

			//alle Stat Objekte von arl
			mystats.Serialize(arl);
		}		
		
		//repair forms
		BOOL posfound,negfound;

		CTypedPtrList < CObList, CFormObj*> tempforms;

		POSITION p;
		p = mypages.GetHeadPosition();
		while (p) {
			CPage* pg = mypages.GetAt(p);
			if (pg->GetType() == CPage::PT_FORM) {
				posfound = FALSE;
				negfound = FALSE;
				POSITION fpos = myforms.GetHeadPosition();
				while (fpos) {
					CFormObj* pf = myforms.GetAt(fpos);
					if ((CString)pg->GetIdNr() == (CString) pf->GetPageRef()) {
						if (pf->rtype == CFormObj::CResultState::CR_POSITIVE) {
						    tempforms.AddTail(pf);
							posfound = TRUE;
						} else {
							tempforms.AddTail(pf);
							negfound = TRUE;
						}
					}
					if (posfound && negfound) break;
					myforms.GetNext(fpos);
				}
			}
			mypages.GetNext(p);

		}

		myforms.RemoveAll();

		POSITION fpos = tempforms.GetHeadPosition();
		while (fpos) {
			CFormObj* pf = tempforms.GetAt(fpos);
			myforms.AddTail(pf);
			tempforms.GetNext(fpos);
		}

		// Vorbelegungen für alte Versionen
		if (DOCVER < 125 ){
			CItem::AddStandardAttribNames();
		}
		
		// Vorbelegungen für alte Versionen
		if (DOCVER < 140 ){
			CItem::AddStandardAttribNames2();
		}

		// Varianten für Subkatalog hinzufügen
		if (DOCVER < 128 ){
			AddSubItemEx();
		}

		//feste Attribute für Subitems hinzufügen
		if (DOCVER < 129 ){
			CItem::AddSubitemStandardAttribNames();
		}

		// Vorbelegungen für alte Versionen
		if (DOCVER < 145 ){
			CUserData::AddStandardAttribNames();
		}

		// Vorbelegungen für alte Versionen
		if (DOCVER < 147 ){
			CUserData::AddStandardAttribNames2();
		}

		if (DOCVER != SCHEMA) {
			int i = AfxMessageBox("Achtung: Die Dateien des Projekts (*.ist*) entstammen einer älteren Version.\nDie Dateien werden beim Abspeichern konvertiert.\nEs wird dringend empfohlen vor der Konvertierung eine\nSicherheitskopie der Orginaldateien zu erstellen !\nFalls Sie kein Kopie haben, beenden Sie das\n Programm jetzt OHNE ABZUSPEICHERN !\n",MB_ICONEXCLAMATION);
		}
		//repair subitems
		CMultiMap simap;
		//doppelte löschen 
		POSITION pos = mysubitems.GetHeadPosition();
		while (pos) {
			CSubItem* pf = mysubitems.GetAt(pos);
			if (!simap.Find(pf->GetIdNr()) ) {
				simap.Insert(pf->GetIdNr(),pf);
				mysubitems.GetNext(pos);
			} else {
			 POSITION ptemp = pos;
		     mysubitems.GetNext(pos);
			 mysubitems.RemoveAt(ptemp);
			 delete pf;
			}
		}
		
		
		InitDataLinks();
	}

	if (fpl) delete fpl; 
	if (fpu) delete fpu; 
	if (fpc) delete fpc; 
}

/////////////////////////////////////////////////////////////////////////////
// CIstoolDoc diagnostics

#ifdef _DEBUG
void CIstoolDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CIstoolDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CIstoolDoc commands

BOOL CIstoolDoc::OnOpenDocument(LPCTSTR lpszPathName) 
{
	if (!CUtil::CheckFileExtension((CString)lpszPathName, "ist")) return FALSE; 

	CString DocumentDir = admin.GetFilenames(lpszPathName);
	m_shop.m_Catalog = DocumentDir;

	// alle INI-Einträge auf Projektebene
	Cpilotini::InitializeINIFile(this);

	CString Mode = Cpilotini::GetProjectProfileString("multiuser","share");
	if ( Mode == CString("exclusive")) {
		if(!admin.ExclusiveOpenAllowed()) return FALSE;
	}
	if ( Mode == CString("multiuser")) {
		if(admin.RegisterUser()) return FALSE;
	}

	if (!CDocument::OnOpenDocument(lpszPathName))
			return FALSE;

	m_pathname = lpszPathName;
	AfxBeginThread(ThreadMakeBackup,m_pathname.GetBuffer(256));
	
	m_DocIsOpen=TRUE;
	m_shop.m_Catalog = DocumentDir;


	p_liveviewpi =  NULL;
	if (!(  Cpilotini::GetSPilotProfileString("liveview","status")==(CString)"off"))
	{
		CString Cgi;
		if (!m_shop.LocCgiOnSrvAlias.IsEmpty())
					Cgi = m_shop.LocCgiOnSrvAlias;
		else
					Cgi = m_shop.LocCgiOnServer;
		CString port;
		int i = m_shop.LocWebServer.Find(":",10);
		if (i >= 10) {
			port = m_shop.LocWebServer.Right(m_shop.LocWebServer.GetLength() - i - 1);
		} else port = "80";

		p_liveviewpi = CUtil::StartLiveView(m_shop.m_Catalog,
			Cgi + "/",
			m_shop.CatalogOnServer + "/", port);
	}
	// Sprachdatei einlesen
	CSprache sprache(this);
	sprache.ReadLanguageFile(m_shop.lang_name);

	// Combobox fuer Subkatalogauswahl
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	d->RemoveAll();


	// KatalogID des ersten Eintrag holen
	POSITION p = myitems.GetHeadPosition();
	int subcatid = 0;
	if (p) {
		CItem *it = (CItem *) myitems.GetAt(p);
		while (it->linkobj && it) { // erster Artikel der keine Verknüpfung ist finden
			it = (CItem*) it->linkobj;
		}
		if (it->itemexroot)  subcatid = (it->itemexroot)->subcatid;
	}

	p = mysubcatalogs.GetHeadPosition();
	CSubCatalog *firstsubcat;
	while (p) 
	{
		CSubCatalog *s = (CSubCatalog*) mysubcatalogs.GetAt(p);
		// index merken
		if (s->subcatid == subcatid) {
			CString nr;
			nr.Format("%2d - %s (%s)",s->subcatid,s->name,s->langname);
			firstsubcat = s; d->insertCombo((void*)s,nr);
		}
		else {
			CString nr;
			nr.Format("%2d - %s (%s)",s->subcatid,s->name,s->langname);
			d->insertCombo((void*) s,nr);
		}
		mysubcatalogs.GetNext(p);
	}
	d->SetSelect((void*) firstsubcat);

	ReadjustSubkatalog();

	//m_pMListView->SetupDynColumns();

	// Sheets deaktivieren
//	pMFRAME->inactivate_sheet_views();

	// Projektbeschreibung anzeigen
	m_pHTMLView->OnProjectNotes();

	if (m_pTabView) 	
		m_pTabView->m_t_files.m_bFirstStart = true;
	
	return TRUE;
}



BOOL CIstoolDoc::OnSaveDocument(LPCTSTR lpszPathName) 
{
	if (Cpilotini::GetProjectProfileString("multiuser","share") == CString("exclusive")) {
		if(!admin.OperationAllowed(CAdmin::SaveCalatog)) return FALSE;
		Katalog(1); // Katalog sicheren
		return CDocument::OnSaveDocument(lpszPathName);
	} else {
		Katalog(1); // Katalog sicheren
		return CDocument::OnSaveDocument(lpszPathName);
	}
}

// laesst die Id entweder
// auf der alten Id, falls dies nicht
// vorhanden ist oder ermittelt
// eine neue Id als maxwert
void CIstoolDoc::GetPageId(CPage *pg)
{
	int max=0;

	CString nr;
	CString old;
	int newnr = 0;
	old = pg->GetIdNr();

	CPage* page;
	POSITION p = mypages.GetHeadPosition();
	if (old.GetLength() == 0) newnr = 1; 
	while (p) 
	{
		page = (CPage*) mypages.GetAt(p);
		int inr = page->GetIntIdNr();
		// feste Seiten nicht berücksichtigen
		if ((inr >= START_INFO_PAGE) && (inr < END_INFO_PAGE))
			inr -= START_INFO_PAGE;
		if ((inr >= START_FORM_PAGE) && (inr < END_FORM_PAGE))
			inr -= START_FORM_PAGE;
		if ((inr >= START_DIR_PAGE) && (inr < END_DIR_PAGE))
			inr -= START_DIR_PAGE;
		// nr ist schon vorhanden, deshalb neue bilden
		if (old == (nr = page->GetIdNr())) newnr = 1;
		if (inr > max) max = inr;
		mypages.GetNext(p);
	}
	if (newnr) {
		pg->SetItem(NULL); // keine Artikel
		nr.Format("%d",max + 10);
		pg->setIdNr(nr);
	}
}


void CIstoolDoc::InitDataLinks()
{
	int f = 0;

	CWaitCursor cur;

   	POSITION i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		if (!it->GetLink()) {
			// Benutzerdefinierte Felder Item
			// Pointer einrichten, da bei Serialisierung
			// die Pointer zu den Namen noch nicht vorliegt
			if (!CItem::extra_attrib_name.IsEmpty()) {
					POSITION pad = it->extra_attrib_data.GetHeadPosition();
					while (pad) {
						CCatAttribData *ad = it->extra_attrib_data.GetAt(pad);
						POSITION pan = CItem::extra_attrib_name.GetHeadPosition();
						while (pan) {
							CCatAttribName *an = CItem::extra_attrib_name.GetAt(pan);
							if ((ad->name == an->name) && 
								(an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) {
								ad->Setup(an);
								break;
							}
							CItem::extra_attrib_name.GetNext(pan);
						}
						it->extra_attrib_data.GetNext(pad);
				}	
			}
		}
		else { //Zeiger auf Original eintragen
			CItem* item;
			int start = 0;
			while (item = (CItem*) CIstoolDoc::itemmap.Find(it->GetIdNr(),start))
			{ // erstes Original suchen
				if (!item->GetLink()) {
				        it->linkobj = item;
						break;
				}
			}
		}
		myitems.GetNext(i);
	}


	BOOL cartpagefound = FALSE;
	BOOL searchpagefound = FALSE;
	BOOL messagepagefound = FALSE;

	POSITION p = mypages.GetHeadPosition();
	// find root 
	while (p) { 
		CPage* pa = mypages.GetAt(p);
		if (strcmp(pa->GetPageRef(),"-1") == 0) {
			pa->SetParent(0);
			pa->SetItem(0);
			if (pa->GetIntIdNr() == CPage::DPT_LOGINOK) {
				pa->SetType(CPage::PT_CUSTOMPAGE);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pa->GetIntIdNr() == CPage::DPT_LOGINERR) {
				pa->SetType(CPage::PT_CUSTOMPAGE);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pa->GetIntIdNr() == CPage::DPT_LOGINEING) {
				pa->SetType(CPage::PT_LOGINEING);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pa->GetIntIdNr() == CPage::DPT_AGB) {
				pa->SetType(CPage::PT_CUSTOMPAGE);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pa->GetIntIdNr() == CPage::DPT_BESTELLLISTE) {
				pa->SetType(CPage::PT_CUSTOMPAGE);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if ((pa->GetIntIdNr()  >= START_INFO_PAGE) && (pa->GetIntIdNr()  < END_INFO_PAGE)) {
				pa->SetType(CPage::PT_INFO);
				pa->otype = CCatObj::CO_FIXED;
			}
			if ((pa->GetIntIdNr()  >= START_FORM_PAGE) && (pa->GetIntIdNr()  < END_FORM_PAGE)) {
				pa->SetType(CPage::PT_FORM);
				pa->otype = CCatObj::CO_FIXED;
			}
			if ((pa->GetIntIdNr()  >= START_DIR_PAGE) && (pa->GetIntIdNr()  < END_DIR_PAGE)) {
				pa->SetType(CPage::PT_DIR);
				pa->otype = CCatObj::CO_FIXED;
			}
			walkObj(pa);
			f = 1;
 		}
		if (pa->GetIntIdNr() == CPage::DPT_CART) {
			cartpagefound =  TRUE;
			pa->otype = CCatObj::CO_FIXED;
		}
		if (pa->GetIntIdNr() == CPage::DPT_SEARCH) {
			searchpagefound =  TRUE;
			pa->otype = CCatObj::CO_FIXED;
		}
		if (pa->GetIntIdNr() == CPage::DPT_MESSAGE) {
			messagepagefound =  TRUE;
			pa->otype = CCatObj::CO_FIXED;
		}
		if (strcmp(pa->GetPageRef(),"-2") == 0) {
			pa->SetParent(0);
			pa->SetItem(0);
			pa->otype = CCatObj::CO_FIXED;
			pa->SetType(CPage::PT_STORE);
			walkObj(pa);
 		}

		mypages.GetNext(p);
	}
	//Fehlende Seiten anlegen
	if (!cartpagefound) {
		class CPage *p = (CPage*) new CPage(&mypages,FALSE);
		p->setIdNr(CPage::PageDef::DPT_CART);
		p->setPageRef("-1");
		p->SetTitel("Warenkorb");
		p->setDescription("Template für Warenkorb");
		CFrame* f =  CUtil::GetFrame(CFrame::FT_CART);
		p->setTemplate(f->GetTemplate());
		p->setPicture(f->GetTemplate());  //missbraucht für 2. Template
		p->SetType(CPage::PT_CART);
		p->SetOType(CCatObj::CO_FIXED);
		mypages.AddTail(p);
	}
	if (!searchpagefound) {
		class CPage *p = (CPage*) new CPage(&mypages,FALSE);
		p->setIdNr(CPage::PageDef::DPT_SEARCH);
		p->setPageRef("-1");
		p->SetTitel("Suchen");
		p->setDescription("Template für Suchergebnisse");
		CFrame* f =  CUtil::GetFrame(CFrame::FT_SEARCH);
		p->setTemplate(f->GetTemplate());
		p->setPicture(f->GetTemplate());  //missbraucht für 2. Template
		p->SetType(CPage::PT_SEARCH);
		p->SetOType(CCatObj::CO_FIXED);
		mypages.AddTail(p);
	}
	if (!messagepagefound) {
		class CPage *p = (CPage*) new CPage(&mypages,FALSE);
		p->setIdNr(CPage::PageDef::DPT_MESSAGE);
		p->setPageRef("-1");
		p->SetTitel("Meldungen");
		p->setDescription("Template für Medlungen");
		CFrame* f =  CUtil::GetFrame(CFrame::FT_MESSAGE);
		p->setTemplate(f->GetTemplate());
		p->setPicture(f->GetTemplate());  //missbraucht für 2. Template
		p->SetType(CPage::PT_MESSAGE);
		p->SetOType(CCatObj::CO_FIXED);
		mypages.AddTail(p);
	}

    // Optimierung später

	// Benutzerdefinierte Felder ItemEx
   	i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		if (!CItemEx::extra_attrib_name.IsEmpty()) {
			CItemEx* ie = it->itemexroot;
			while (ie) { //für alle Subkataloge
				POSITION pad = ie->extra_attrib_data.GetHeadPosition();
				while (pad) {
					CCatAttribData *ad = ie->extra_attrib_data.GetAt(pad);
					POSITION pan = CItemEx::extra_attrib_name.GetHeadPosition();
					while (pan) {
						CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(pan);
						if (ad->name == an->name) {
							ad->Setup(an);
							break;
						}
						CItemEx::extra_attrib_name.GetNext(pan);
					}
					ie->extra_attrib_data.GetNext(pad);
				}	
				ie=ie->next;
			}
		}

		//Links auf Subitems (Varianten)
		if (!it->GetLink()) { // nicht für Verknüpfungen
			POSITION s = mysubitems.GetHeadPosition();
			CSubItem* first = 0;
			CSubItem* prev = 0;
			while (s) {
				CSubItem* sit = mysubitems.GetAt(s);
				if (strcmp(sit->GetItemRef(),it->GetIdNr()) == 0) {
					if (!first) {
						first = sit;
						prev = sit;
						sit->SetPrev(0);
						it->SetSubItem(sit);
					} else {
						prev->SetNext(sit);
						sit->SetPrev(prev);
					}
					prev = sit;
					sit->SetParent(it->GetParent());
				}
				mysubitems.GetNext(s);
			}
		} else 
			it->SetSubItem(NULL);

		myitems.GetNext(i);
	}


	i = myuserlist.GetHeadPosition();
	while (i) {
		CUserData *u = myuserlist.GetAt(i);
		// Benutzerdefinierte Felder CUserData
		if (!CUserData::extra_attrib_name.IsEmpty()) {
				POSITION pad = u->extra_attrib_data.GetHeadPosition();
				while (pad) {
					CCatAttribData *ad = u->extra_attrib_data.GetAt(pad);
					POSITION pan = CUserData::extra_attrib_name.GetHeadPosition();
					while (pan) {
						CCatAttribName *an = CUserData::extra_attrib_name.GetAt(pan);
						if (ad->name == an->name) {
							ad->Setup(an);
							break;
						}
						CUserData::extra_attrib_name.GetNext(pan);
					}
					u->extra_attrib_data.GetNext(pad);
				}	
		}
		myuserlist.GetNext(i);
	}

	if (!mystats.IsEmpty()) {
		CStatObj* stat = mystats.GetTail();
		i = stat->myorders.GetHeadPosition();
		while (i) {
			COrderItem *oi = stat->myorders.GetAt(i);
			// Benutzerdefinierte Felder CUserData
			if (!CUserData::extra_attrib_name.IsEmpty()) {
					POSITION pad = oi->extra_attrib_data_user.GetHeadPosition();
					while (pad) {
						CCatAttribData *ad = oi->extra_attrib_data_user.GetAt(pad);
						POSITION pan = CUserData::extra_attrib_name.GetHeadPosition();
						while (pan) {
							CCatAttribName *an = CUserData::extra_attrib_name.GetAt(pan);
							if (ad->name == an->name) {
								ad->Setup(an);
								break;
							}
							CUserData::extra_attrib_name.GetNext(pan);
						}
						oi->extra_attrib_data_user.GetNext(pad);
					}	
			}
			stat->myorders.GetNext(i);
		}
		i = stat->myorders.GetHeadPosition();
		while (i) {
			COrderItem *oi = stat->myorders.GetAt(i);
			// Benutzerdefinierte Felder COrderItem
			if (!COrderItem::extra_attrib_name.IsEmpty()) {
					POSITION pad = oi->extra_attrib_data.GetHeadPosition();
					while (pad) {
						CCatAttribData *ad = oi->extra_attrib_data.GetAt(pad);
						POSITION pan = COrderItem::extra_attrib_name.GetHeadPosition();
						while (pan) {
							CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(pan);
							if (ad->name == an->name) {
								ad->Setup(an);
								break;
							}
							CUserData::extra_attrib_name.GetNext(pan);
						}
						oi->extra_attrib_data.GetNext(pad);
					}	
			}
			stat->myorders.GetNext(i);
		}
	}

	i = mysubitems.GetHeadPosition();
	while (i) {
		CSubItem *u = mysubitems.GetAt(i);
		// Benutzerdefinierte Felder CSubItem
		if (!CItem::extra_attrib_name.IsEmpty()) {
				POSITION pad = u->extra_attrib_data.GetHeadPosition();
				while (pad) {
					CCatAttribData *ad = u->extra_attrib_data.GetAt(pad);
					POSITION pan = CItem::extra_attrib_name.GetHeadPosition();
					while (pan) {
						CCatAttribName *an = CItem::extra_attrib_name.GetAt(pan);
//				        AfxMessageBox(ad->name);
						if (ad->name == an->name) {
							ad->Setup(an);
							break;
						}
						CItem::extra_attrib_name.GetNext(pan);
					}
					u->extra_attrib_data.GetNext(pad);
				}	
		}
		mysubitems.GetNext(i);
	}
	BuildDefOrderStateList();
}

void CIstoolDoc::BuildDefOrderStateList() {
	BOOL bFound = FALSE;
	POSITION p = myalists.GetHeadPosition();
	while (p) {
		CAList* a = myalists.GetAt(p);
		CString s = a->GetIdNr();
		if (s.CompareNoCase("xorderstatus") == 0) {
			bFound = TRUE;
			break;
		}
		myalists.GetNext(p);
	}
	if (!bFound) {
		CAList* pNew = new CAList;
		pNew->setIdNr("xorderstatus");
        pNew->setDescription("Auftrag eingegangen,Auftrag angenommen,Waren versendet");
		myalists.AddTail(pNew);
	}
}

void CIstoolDoc::walkObj(CPage *pp)
{
	{
		POSITION i = myitems.GetHeadPosition();
		CItem* first = 0;
		CItem* prev = 0;
		while (i) {
			CItem* it = myitems.GetAt(i);
			if (strcmp(it->GetPageRef(),pp->GetIdNr()) == 0) {
				if (!first) {
					first = it;
					prev =it;
					it->SetPrev(0);
					pp->SetItem(it);
				} else {
					prev->SetNext(it);
					it->SetPrev(prev);
				}
				it->SetParent(pp);
				prev = it;
			}
			it->SetSubItem(0); //temporär
			myitems.GetNext(i);
		}
		if (first) prev->SetNext(0);
    }
	{
		POSITION p = mypages.GetHeadPosition();
		CPage* first = 0;
		CPage* prev = 0;
		while (p) { 
			CPage* pa = mypages.GetAt(p);
			if (strcmp(pa->GetPageRef(),pp->GetIdNr()) == 0) {
				if (!first) {
					first = pa;
					prev =  pa;
					pa->SetPrev(0);
				} else {
					prev->SetNext(pa);
					pa->SetPrev(prev);
				}
				pa->SetParent(pp);
				pa->SetItem(0);
				prev = pa;
				walkObj(pa);
			}
			mypages.GetNext(p);
		}
		if (first) prev->SetNext(0);
	}
}


void CIstoolDoc::DeleteContents() 
{
	CDocument::DeleteContents();

//	if (Cpilotini::GetProjectProfileString("multiuser","share") == CString("exclusive")) {
//		if (pOpenLockFile) pOpenLockFile->Close();
//		delete pOpenLockFile;
//		pOpenLockFile = NULL;  
//	}

	if (p_liveviewpi) {
		TerminateProcess(p_liveviewpi->hProcess,0);
		CloseHandle( p_liveviewpi->hProcess );
		CloseHandle( p_liveviewpi->hThread );
		delete p_liveviewpi;
        p_liveviewpi =  NULL;
	}

	POSITION i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		delete it;
		myitems.GetNext(i);
	}
	myitems.RemoveAll();

	i = mysubitems.GetHeadPosition();
	while (i) {
		CSubItem* it = mysubitems.GetAt(i);
		delete it;
		myitems.GetNext(i);
	}
	mysubitems.RemoveAll();

	i = mypages.GetHeadPosition();
	while (i) {
		CPage* pg = mypages.GetAt(i);
		delete pg;
		mypages.GetNext(i);
	}
	mypages.RemoveAll();
	
	
	i = myframes.GetHeadPosition();
	while (i) {
		CFrame* fr = myframes.GetAt(i);
		delete fr;
		myframes.GetNext(i);
	}
	myframes.RemoveAll();

	i = myextfiles.GetHeadPosition();
	while (i) {
		CExtFileObj* ef = myextfiles.GetAt(i);
		delete ef;
		myextfiles.GetNext(i);
	}
	myextfiles.RemoveAll();

	i = mystats.GetHeadPosition();
	while (i) {
		CStatObj* so = mystats.GetAt(i);
		delete so;
		mystats.GetNext(i);
	}
	mystats.RemoveAll();

	i = myalists.GetHeadPosition();
	while (i) {
		CAList * al = myalists.GetAt(i);
		delete al;
		myalists.GetNext(i);
	}
	myalists.RemoveAll();

	i = myuserlist.GetHeadPosition();
	while (i) {
		CUserData * u = myuserlist.GetAt(i);
		delete u;
		myuserlist.GetNext(i);
	}
	myuserlist.RemoveAll();

	i = myhaendlerlist.GetHeadPosition();
	while (i) {
		CHaendlerData * u = myhaendlerlist.GetAt(i);
		delete u;
		myhaendlerlist.GetNext(i);
	}
	myhaendlerlist.RemoveAll();

	i = mysubcatalogs.GetHeadPosition();
	while (i) {
		CSubCatalog * u = mysubcatalogs.GetAt(i);
		delete u;
		mysubcatalogs.GetNext(i);
	}
	mysubcatalogs.RemoveAll();

	i = myaufschlaglist.GetHeadPosition();
	while (i) {
		CAufschlag *a = myaufschlaglist.GetAt(i);
		delete a;
		myaufschlaglist.GetNext(i);
	}
	myaufschlaglist.RemoveAll();

	i = myzonenlist.GetHeadPosition();
	while (i) {
		CLieferzone *a = myzonenlist.GetAt(i);
		delete a;
		myzonenlist.GetNext(i);
	}
	myzonenlist.RemoveAll();

	// Löschen der Daten von VisualForms
	i = m_VisualFormsSeiten.GetHeadPosition();
	while (i) {
		CVFSeite* a = m_VisualFormsSeiten.GetAt(i);
		delete a;
		m_VisualFormsSeiten.GetNext(i);
	}
	m_VisualFormsSeiten.RemoveAll();

	i = m_VisualFormsLinien.GetHeadPosition();
	while (i) {
		CVFLine* a = m_VisualFormsLinien.GetAt(i);
		delete a;
		m_VisualFormsLinien.GetNext(i);
	}
	m_VisualFormsLinien.RemoveAll();

	i = m_VisualFormsTexte.GetHeadPosition();
	while (i) {
		CVFText* a = m_VisualFormsTexte.GetAt(i);
		delete a;
		m_VisualFormsTexte.GetNext(i);
	}
	m_VisualFormsTexte.RemoveAll();

	mysubcatalogs.RemoveAll();
	CItem::extra_attrib_name.RemoveAll();
	CItemEx::extra_attrib_name.RemoveAll();
	CUserData::extra_attrib_name.RemoveAll();

	i = mykfilter.GetHeadPosition();
	while (i) {
		CKundenFilter* a = mykfilter.GetAt(i);
		delete a;
		mykfilter.GetNext(i);
	}
	mykfilter.RemoveAll();



	DelReset();
	DelResetLokal();

    m_shop.m_Catalog = "";
	CUtil::m_isdecode = FALSE;

	UpdateAllViews(NULL);
}

void CIstoolDoc::OnVorlagenverz() 
{
	CVorlagenVerz VorlagDlg;
	VorlagDlg.m_VorlagenVerz = m_shop.m_Catalog;
	if (!(IDOK==VorlagDlg.DoModal())) return;
	m_shop.m_Catalog=VorlagDlg.m_VorlagenVerz;
	SetModifiedFlag(TRUE);
}


void CIstoolDoc::OnFileNew() 
{
	if (IsModified()) {
		int ret = AfxMessageBox("Soll das aktuelle Projekt gespeichert werden ?", MB_YESNO);
		if (ret==IDYES) {
		   OnFileSave(); 
		}
	}
	DeleteContents();

	CSprache sprache(this);
	sprache.ReadLanguageFile(m_shop.lang_name);

	SetTitle("NeuerShop");
	m_shop.SetDefaults();
    ShopWizzard sw(this);
	if (sw.NewShop()) {
		SetPathName(m_shop.m_Catalog + "\\NeuerShop.ist",FALSE);
		CItem::AddStandardAttribNames();
		CItem::AddStandardAttribNames2();
		CUserData::AddStandardAttribNames();
		CUserData::AddStandardAttribNames2();

		InitDataLinks();
		WriteCgi(m_shop.logotext);			// das erste CGI für Schnellansicht erzeugen
		m_DocIsOpen=TRUE;

		// alle INI-Einträge auf Projektebene
		Cpilotini::InitializeINIFile(this);

		UpdateAllViews(NULL);
		SetModifiedFlag(TRUE);
		DOCVER = SCHEMA;

		CString Cgi;
		if (!m_shop.LocCgiOnSrvAlias.IsEmpty())
			Cgi = m_shop.LocCgiOnSrvAlias;
		else
			Cgi = m_shop.LocCgiOnServer;


		CString port;
		int i = m_shop.LocWebServer.Find(":",10);
		if (i >= 10) {
			port = m_shop.LocWebServer.Right(m_shop.LocWebServer.GetLength() - i - 1);
		} else port = "80";

		
		p_liveviewpi =  NULL;
		if (!(  Cpilotini::GetSPilotProfileString("liveview","status")==(CString)"off")) {
		p_liveviewpi = CUtil::StartLiveView(m_shop.m_Catalog,
			Cgi + "/",
			m_shop.CatalogOnServer + "/",port);
		}
	} else {
		SetTitle("kein Shop geladen");
		SetPathName("kein Shop geladen.ist",FALSE);
	}
}

void CIstoolDoc::OnUpdateFileSave(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnUpdateFileSaveAs(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnUpdateEditCopy(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(FALSE);
}

void CIstoolDoc::OnUpdateEditCut(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(FALSE);
}

void CIstoolDoc::OnUpdateEditDelete(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(FALSE);
}

void CIstoolDoc::OnUpdateEditPaste(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(FALSE);
}

void CIstoolDoc::OnUpdateImport(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnUpdateVorlagenverz(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

CItem* CIstoolDoc::GetFirstPageItem(CString PageId)
{
	POSITION i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		if (strcmp(it->GetPageRef(),PageId) == NULL) {
			if (it->GetPrev() == NULL) return it;
		} 	
		myitems.GetNext(i);
	}
	return NULL;
}

void CIstoolDoc::TempExportPage(CString & str, CString id)
{
	WriteLists(NULL,&str, 1);
	POSITION p = mypages.GetHeadPosition();
	// find page
	while (p) { 
		CPage* pa = mypages.GetAt(p);
		if (atoi(pa->GetIdNr())==atoi(id)) {
			WritePage(pa,&str);
 		}
		mypages.GetNext(p);
	}
}

void CIstoolDoc::TempExportItem(CString &str, CString id)
{
	WriteLists(NULL,&str, 1);
	POSITION p = myitems.GetHeadPosition();
	// find page
	while (p) { 
		CItem* pi = myitems.GetAt(p);
		if (strcmp(pi->GetIdNr(),id) == 0) {
			WriteItem(pi,&str);
 		}
		myitems.GetNext(p);
	}
}

void CIstoolDoc::OnKurzbeschreibung() 
{
   HWND hwnd =
   HtmlHelp(
             GetDesktopWindow(),
             AfxGetApp()->m_pszHelpFilePath,
             HH_DISPLAY_TOPIC,
             NULL) ;
}

void CIstoolDoc::Katalog(int mode) {
	CString CatFile = m_shop.m_Catalog + "\\catalog.dbs";
	TRY
	{	
		CStdioFile* df = NULL;
		CStdioFile* f = new CStdioFile(CatFile.GetBuffer(1024), CFile::modeCreate | CFile::modeWrite | CFile::typeText );

		WriteLists(f,(CString*) 0, !mode);

		POSITION p = mypages.GetHeadPosition();
		// find root 
		while (p) { 
			CPage* pa = mypages.GetAt(p);
			if (strcmp(pa->GetPageRef(),"-1") == 0) {
				WriteCatalog(pa,f,df,!mode);
 			}
			if ((strcmp(pa->GetPageRef(),"-2") == 0)) {
				WriteCatalog(pa,f,df,!mode);
 			}
			mypages.GetNext(p);
		}
		WriteSitem(f,(CString*) 0, !mode);
		if (df) df->Close();
		f->Close();
		if (df) delete df;
		delete f;
	}
	CATCH( CFileException, e )
	{
		CString err;
		err.Format("Fehler: %d",e->m_cause);
		AfxMessageBox(CatFile + ": Konnte Datei nicht erstellen\n" + err,
		MB_ICONEXCLAMATION);
	}
	END_CATCH
	if (mode) { //zusätzliche Dateien bei Sicherung
		TRY
		{	
			CString Seiten  = m_shop.m_Catalog + "\\seiten.txt";
			CString Artikel = m_shop.m_Catalog + "\\artikel.txt";

			CStdioFile* catalog = new CStdioFile(CatFile.GetBuffer(1024), CFile::modeRead | CFile::typeText );;
			CStdioFile* a = new CStdioFile(Artikel.GetBuffer(1024), CFile::modeCreate | CFile::modeWrite | CFile::typeText );
			CStdioFile* s = new CStdioFile(Seiten.GetBuffer(1024), CFile::modeCreate | CFile::modeWrite | CFile::typeText );
			CString d = "\";\"";

			CString fline = "\"SeitenNr" +d+ "ArtikelNr" +d+ "Beschreibung" +d+ "Preis\"\n";
			a->WriteString(fline);
			
			fline = "\"SeitenNr" +d+ "SeitenReferenz" +d+ "Beschreibung\"\n";
			s->WriteString(fline);

			CString line;
			
			while (catalog->ReadString(line)) {
				if (line.Left(4) == "item") {
					line = line.Right(line.GetLength() -7);
					line.Replace(SEP,d);
					a->WriteString("\"" + line + "\"\n");
				}
				if (line.Left(4) == "page") {
					line = line.Right(line.GetLength() -7);
					line.Replace(SEP,d);
					s->WriteString("\"" + line  + "\"\n");
				}
			}
			s->Close();
			a->Close();
			catalog->Close();
		}
		CATCH( CFileException, e )
		{
			CString err;
			err.Format("Fehler: %d",e->m_cause);
			AfxMessageBox("Fehler beim Erstellen der Export-Dateien\n" + err,
			MB_ICONEXCLAMATION);
		}
		END_CATCH
	}
}

// mode > 0 = Kataog sichern
void CIstoolDoc::OnKatalog() 
{
	Katalog(0);
}

void CIstoolDoc::OnWebsite() 
{
	OnCommonWebsite(FALSE);
}

BOOL CIstoolDoc::OnCommonWebsite(BOOL liveview) 
{	
	
	SaveSheets();

   //Frames aus Vorlage erzeugen
	CString s;
    CString navi_template, order_template, cart_template;
	CString merchack, emailmerchant, custack, emailmerreply;
	CString csubject, msubject, search_template, notfound_template;	
	CString showwk_template;
	CString search_text;
	CString errmsg_templ, okmsg_templ;
	BOOL positionenzaehlen,keinwarenkorb;
	CString jsmvars;

	if (!CUtil::IsLicenseValid(m_shop.WebServer,m_shop.LicenseKey) && !liveview) {
			CUtil::ShowInvalidLicense();
			return false;
	}

// bei Testversion hartcodiert limitieren
#ifdef testbin
    if ((count > 35) && !liveview) {
		AfxMessageBox("Diese Testversion kann maximal 35 Artikel verarbeiten");
	}
#endif
	
	if (myhaendlerlist.IsEmpty()) {
		AfxMessageBox("Sie müssen mindestens den Standardhändler definieren um fortfahren zu können\n\
(Unter dem Icon Bestellung|Händler im linken Fenster (Katalog))");
		return false;
	}

	if(
		(m_shop.datenbankschema_veraendert_local &&  ((m_shop.m_destin == 0) || liveview)
		)
		|| (m_shop.datenbankschema_veraendert_remote && (m_shop.m_destin)
		)
	  ) {
		AfxMessageBox("Sie haben die Datenbankstruktur verändert, indem Sie ein Feld\n\
hinzugefügt oder gelöscht haben. Sie müssen die Datenbank neu anlegen\n\
damit diese Änderungen berücksichtigt werden können.\n\
siehe Hauptmenü (Datenbank|Anlegen))");
		return false;
	}

	if (m_shop.ShopLayout == CShop::LO_ALTERNATE) {
		s.LoadString(IDS_INDEX4);
		CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop); }
	if (m_shop.ShopLayout == CShop::LO_NAVI) {
		s.LoadString(IDS_INDEX3);
		CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop); }
	if (m_shop.ShopLayout == CShop::LO_STANDARD) {
		s.LoadString(IDS_INDEX2);
		CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop); }
	if (m_shop.ShopLayout == CShop::LO_BASIC) {
		s.LoadString(IDS_INDEX1);
		CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop); }

	m_shop.jsm_html.enabled = FALSE;
	m_shop.jsm_js.enabled = FALSE;

	// JS Menu
	if ((m_shop.ShopLayout == CShop::LO_ALTERNATE) || (m_shop.ShopLayout == CShop::LO_NAVI)) {
		POSITION p = myframes.GetHeadPosition();
		while (p) { 
			CFrame* f = myframes.GetAt(p);
			if ((f->m_enablejsnavi) && (f->GetType() == CFrame::FT_NAVI)) {

				m_shop.jsm_html.enabled = TRUE;
				m_shop.jsm_js.enabled = TRUE;
				f->m_ecke.enabled = TRUE;
				f->m_eckeplus.enabled = TRUE;
				f->m_eckeminus.enabled = TRUE;
				f->m_t.enabled = TRUE;
				f->m_tplus.enabled = TRUE;
				f->m_tminus.enabled = TRUE;
				f->m_vertikal.enabled = TRUE;
				f->m_platzhalter.enabled = TRUE;
				f->m_bgimg.enabled = TRUE;
				
				if (m_shop.ShopLayout == CShop::LO_ALTERNATE)  { 
					if (!f->m_jsmenueoben) s.LoadString(IDS_INDEX5);
					else s.LoadString(IDS_INDEX6);
				} else {
					if (!f->m_jsmenueoben) s.LoadString(IDS_INDEX7); //jS Menue unten
					else s.LoadString(IDS_INDEX8);
				}
				CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop);
				CString nh; nh.Format("%d",f->m_naviframeheight);
				CUtil::ReplaceFirst(s,"__NAVHEIGHT__",nh);
				TRY
				{ // start html-Datei für JS-Menü 
					CString jsm;
					jsm.LoadString(IDS_JSM_HTML);

					CStdioFile  f(m_shop.m_Catalog + "/" + m_shop.jsm_html.GetFilename(),
												   CFile::modeCreate | CFile::modeWrite | CFile::typeText );
					f.WriteString(jsm);
					f.Close();
				}
				CATCH( CFileException, e )
				{
					CString err;
					err.Format("Fehler: %d",e->m_cause);
					AfxMessageBox(m_shop.m_Catalog + "/" + m_shop.jsm_html.GetFilename() + ": Konnte Datei nicht erstellen\n" + err,
						MB_ICONEXCLAMATION);

				}
				END_CATCH
				TRY
				{ // start html-Datei für JS-Menü 

					HRSRC hrsrc;		//handle of the resource	
					HGLOBAL hmem;		//handle to resource memory
					
					hrsrc=FindResource(NULL,(LPCSTR) IDR_JSM,RT_RCDATA);

					hmem=LoadResource (NULL,hrsrc);

					//lock the resource to get a pointer for it
					char* rd=(char*)LockResource (hmem);
					
					CString jsm = rd;

					CStdioFile  f(m_shop.m_Catalog + "/" + m_shop.jsm_js.GetFilename(),
												   CFile::modeCreate | CFile::modeWrite | CFile::typeText );
					f.WriteString(jsm);
					f.Close();
				}
				CATCH( CFileException, e )
				{
					CString err;
					err.Format("Fehler: %d",e->m_cause);
					AfxMessageBox(m_shop.m_Catalog + "/" + m_shop.jsm_html.GetFilename() + ": Konnte Datei nicht erstellen\n" + err,
						MB_ICONEXCLAMATION);

				}
				END_CATCH




				CString port;
				int i = m_shop.LocWebServer.Find(":",10);
				if (i >= 10) {
					port = m_shop.LocWebServer.Right(m_shop.LocWebServer.GetLength() - i - 1);
				} else port = "";

				CString base; // Basis URL für JS Menüframe
				if (m_shop.m_destin && !liveview) { //Internet
					base = m_shop.WebServer + "/" + m_shop.CatalogOnServer  + "/";
				} else {  //lokal
						if (liveview)
							if (port.IsEmpty())
								base =  "http://127.0.0.1/" + m_shop.CatalogOnServer + "/";
							else
								base =  "http://127.0.0.1:" + port + "/" + m_shop.CatalogOnServer + "/";
						else
							base = m_shop.LocWebServer + "/" + m_shop.CatalogOnServer + "/";
				}

				CString fontsize; fontsize.Format("%d",f->m_fontsize);
				CString enablepm; enablepm.Format("%d",f->m_enablepm);
                CString autoclose; autoclose.Format("%d",f->m_jsmautoclose);
				jsmvars = "var jsmBackground= \"" +f->m_bgimg.GetFilename() +
                        "\"; var jsmstyles     = \"" +f->m_morestyles.GetFilename() +
                        "\"; var jsmBgColor    = \"" +f->m_bgcol +
						"\"; var jsmFgColor    = \"" +f->m_fgcol +   
						"\"; var jsmHiBg       = \"" +f->m_selbgcol +
						"\"; var jsmHiFg       = \"" +f->m_selfgcol +
						"\"; var jsmFont       = \"" +f->m_font +
						"\"; var jsmFontSize   = \"" + fontsize +
						"\"; var jsmFolders    = \"" + enablepm +
						"\"; var jsmBase       = \"" + base +
						"\"; var jsmCorner     = \"" +f->m_ecke.GetFilename() +
						"\"; var jsmCornerPlus = \"" +f->m_eckeplus.GetFilename() +
						"\"; var jsmCornerMinus= \"" +f->m_eckeminus.GetFilename() +
						"\"; var jsmT		    = \"" +f->m_t.GetFilename() +
						"\"; var jsmTPlus      = \"" +f->m_tplus.GetFilename() +
						"\"; var jsmTMinus     = \"" +f->m_tminus.GetFilename() +
						"\"; var jsmVertical   = \"" +f->m_vertikal.GetFilename() +
                        "\"; var jsmautoclose  = \"" + autoclose +
						"\"; var jsmSpace      = \"" +f->m_platzhalter.GetFilename() + "\";\n";
				} else {
				f->m_ecke.enabled = FALSE;
				f->m_eckeplus.enabled = FALSE;
				f->m_eckeminus.enabled = FALSE;
				f->m_t.enabled = FALSE;
				f->m_tplus.enabled = FALSE;
				f->m_tminus.enabled = FALSE;
				f->m_vertikal.enabled = FALSE;
				f->m_platzhalter.enabled = FALSE;
				f->m_bgimg.enabled = FALSE;
			}
			myframes.GetNext(p);
		}
	}
	
	
	POSITION pp = mypages.GetHeadPosition();
	CPage *pa;
	while (pp) { // Seite 0 finden
		pa = mypages.GetAt(pp);
		if (pa->GetIntIdNr() == 0) break;
		mypages.GetNext(pp);
	}
    CUtil::ReplaceFirst(s,"__TITEL__",pa->GetDescription());


	CFrame * f;
    POSITION p = myframes.GetHeadPosition();
	int border = 0;
	while (p) { 
		f = myframes.GetAt(p);
		if (f->Get_border()) { // in Framesets 
  	 		CUtil::ReplaceFirst(s,"__BRDW__",3);
  			CUtil::ReplaceFirst(s,"__BRDW__",3);
			border = 1;
        }
		myframes.GetNext(p);
	}

	if (!border) { // kein Border
		CUtil::ReplaceFirst(s,"__BRDW__",0);
		CUtil::ReplaceFirst(s,"__BRDW__",0);
    }



	CString port;
	int i = m_shop.LocWebServer.Find(":",10);
	if (i >= 10) {
		port = m_shop.LocWebServer.Right(m_shop.LocWebServer.GetLength() - i - 1);
	} else port = "";

	CString CgiOnServer;
	CString WebServer;
	if ((m_shop.m_destin == 0) || liveview) { //lokal
		CgiOnServer  = m_shop.LocCgiOnServer;
	
		if (liveview)
			if (port.IsEmpty())
				WebServer = "http://127.0.0.1";
			else
				WebServer = "http://127.0.0.1:" + port;
		else WebServer = m_shop.LocWebServer;
	} else { // Internet
		CgiOnServer  = m_shop.CgiOnServer;
		WebServer = m_shop.WebServer;
	}


	CString HTTPCgi;
	if (m_shop.m_destin && !liveview)  //Internet
		if (!m_shop.CgiOnSrvAlias.IsEmpty())
			HTTPCgi = m_shop.CgiOnSrvAlias;
		else
			HTTPCgi = m_shop.CgiOnServer;
	else	 //lokal
		if (!m_shop.LocCgiOnSrvAlias.IsEmpty())
			HTTPCgi = m_shop.LocCgiOnSrvAlias;
		else
			HTTPCgi = m_shop.LocCgiOnServer;

	p = myframes.GetHeadPosition();
	while (p) { 
		f = myframes.GetAt(p);
		// Nur bei Layout mit Navigation
        if ((f->GetType() == CFrame::FT_NAVI)  &&
			((m_shop.ShopLayout == CShop::LO_NAVI) || (m_shop.ShopLayout == CShop::LO_ALTERNATE)) ) {
			navi_template = f->GetTemplate();
			CString url =	WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?shownavi,__KEY__";
  			CUtil::ReplaceFirst(s,"__NAVI__",url);
			CUtil::ReplaceFirst(s,"__SIZE__",f->Get_f_hoehe());
			CUtil::ReplaceFirst(s,"__MW__",f->Get_b_breite());
			CUtil::ReplaceFirst(s,"__MH__",f->Get_b_hoehe());
			if (f->Get_scroll()) 
				CUtil::ReplaceFirst(s,"__SCROLL__","AUTO");
			else
				CUtil::ReplaceFirst(s,"__SCROLL__","NO");
			if (f->Get_border()) 
				CUtil::ReplaceFirst(s,"__BORDER__","YES");
			else
				CUtil::ReplaceFirst(s,"__BORDER__","NO");
			url =	WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?jsmenu,__KEY__";
			CUtil::ReplaceFirst(s,"__MYJSM__",url);
		}
        

		// Nur bei Layout mit Warenkorb
        if (f->GetType() == CFrame::FT_CART) {
            cart_template = f->GetTemplate();
		    showwk_template = f->GetAltCartTempl();
            if ((m_shop.ShopLayout == CShop::LO_NAVI) || (m_shop.ShopLayout == CShop::LO_STANDARD)) {
			    CString url =	WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?showcart,__KEY__";
			    CUtil::ReplaceFirst(s,"__CART__",url);
			    CUtil::ReplaceFirst(s,"__SIZE2__",f->Get_f_hoehe());
			    CUtil::ReplaceFirst(s,"__MW__",f->Get_b_breite());
			    CUtil::ReplaceFirst(s,"__MH__",f->Get_b_hoehe());
			    if (f->Get_scroll()) 
			    CUtil::ReplaceFirst(s,"__SCROLL__","AUTO");
			    else
			    CUtil::ReplaceFirst(s,"__SCROLL__","NO");
			    if (f->Get_border()) 
				    CUtil::ReplaceFirst(s,"__BORDER__","YES");
			    else
				    CUtil::ReplaceFirst(s,"__BORDER__","NO");
            }
			positionenzaehlen = f->GetPositionenZaehlen();

			if (m_shop.ShopLayout >= m_shop.LO_BASIC) //  nur bei Basic und Alternate 
				keinwarenkorb = f->GetKeinWarenkorb();
			else
				keinwarenkorb = false;
		}
        if (f->GetType() == CFrame::FT_ORDER) {
			// wird wegen Händlerliste nicht mehr gebraucht
			// f->SetTemplMerchAck("");
			f->SetTemplCustAck("");

			order_template = f->GetTemplate();
            merchack = f->GetTemplMerchAck();
			emailmerchant =f->m_emailmerchant;
			CUtil::ReplaceFirst(emailmerchant,"@","\\@"); //perl 5
			custack = f->GetTemplCustAck();
			emailmerreply = f->m_emailmerreply;
			CUtil::ReplaceFirst(emailmerreply,"@","\\@"); //perl 5
			csubject = f->betreff_kunde;
			msubject = f->betreff_haendler;
		}
        if (f->GetType() == CFrame::FT_SEARCH) {
			search_template = f->GetTemplate();
			notfound_template = f->GetTemplCustAck();
			int nfirst = 0;
			CString t;

			if (f->m_itemid) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_descr) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_ergaenz1) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_ergaenz2) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_zusatz) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_detail) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_ergaenz3) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_ergaenz4) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
		}
        if (f->GetType() == CFrame::FT_MESSAGE) {
			errmsg_templ  = f->GetTemplCustAck();
			okmsg_templ   = f->GetTemplate();
		}
		CString url =	WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?show0,__KEY__";
//        CUtil::ReplaceFirst(s,"__CATALOG__",url);
		myframes.GetNext(p);
	}
	
	if (m_shop.ShopLayout != CShop::LO_BASIC) {
		// index2
		if (m_shop.autoindex2) {
			TRY
			{
				CStdioFile  f(m_shop.m_Catalog + "/" + m_shop.index2.GetFilename(),
											   CFile::modeCreate | CFile::modeWrite | CFile::typeText );
				f.WriteString(s);
				f.Close();
			}
			CATCH( CFileException, e )
			{
				CString err;
				err.Format("Fehler: %d",e->m_cause);
				AfxMessageBox(m_shop.m_Catalog + "/" + m_shop.index2.GetFilename() + ": Konnte Datei nicht erstellen\n" + err,
					MB_ICONEXCLAMATION);

			}
			END_CATCH
			#ifdef _DEBUG
				AfxMessageBox(s);
			#endif
		}
		CString index2_url = WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?index";
 			
		s.LoadString(PRE_INDEX);
		CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop);


		CUtil::ReplaceFirst(s,"__LOCATION__",index2_url);
		CUtil::ReplaceFirst(s,"__LOCATION__",index2_url);
	} else { //BASIC
		CString url =	WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?show0";
        CUtil::ReplaceFirst(s,"__CATALOG__",url);
	}

	if (m_shop.index_keywords) {
		CString keyw,desc;
		POSITION kp = mypages.GetHeadPosition();
		while (kp) { 
			CPage* pa = mypages.GetAt(kp);
			CString t;
			t = pa->GetTitel();
			if (t.GetLength() == 0) t = pa->GetDescription();
			keyw += t + ", ";
			mypages.GetNext(kp);
		}
		CUtil::ReplaceFirst(s,"__KEYWORDS__",keyw);

		POSITION ki = myitems.GetHeadPosition();
		while (ki) { 
			CItem* pi = myitems.GetAt(ki);
			CString t;
			t = pi->GetDescription();
			desc += t + " ";
			mypages.GetNext(ki);
		}
		CUtil::ReplaceFirst(s,"__DESCRIPTION__",desc);

		// Titel für index.html (bei Basic doppelt geschr.)
		POSITION tp = mypages.GetHeadPosition();
		CString t;
		while (tp) { 
				CPage* pa = mypages.GetAt(tp);
				if (pa->GetIntIdNr() == 0) {
					t = pa->GetTitel();
					if (t.GetLength() == 0) t = pa->GetDescription();
					break;
				}
				mypages.GetNext(tp);
		}
	    CUtil::ReplaceFirst(s,"__TITEL__",t);

	}

	if (m_shop.autoindex) {
		TRY
		{
 			CStdioFile f(m_shop.m_Catalog +"/" + m_shop.IndexName.GetFilename(),
										   CFile::modeCreate | CFile::modeWrite | CFile::typeText );
			f.WriteString(s);
			f.Close();
		}
		CATCH( CFileException, e ) {
			CString err;
			err.Format("Fehler: %d",e->m_cause);

			AfxMessageBox( m_shop.IndexName.GetFilename()  + ": Konnte Datei nicht erstellen\n" + err,
				MB_ICONEXCLAMATION);
		}
		END_CATCH
	}
		
	{
		CWaitCursor cur;

		WriteCgi(m_shop.logotext, navi_template, order_template, cart_template, merchack, emailmerchant,
				custack, emailmerreply,csubject, msubject, search_template, notfound_template,
				showwk_template,search_text,errmsg_templ,okmsg_templ,positionenzaehlen,keinwarenkorb,jsmvars,liveview);
	}
	CString DbName;
	int DbType;
	if (m_shop.m_destin && !liveview) { //Internet
		DbName = m_shop.m_db_name;
		DbType = m_shop.db_vend;
	} else { 
		DbName = m_shop.m_loc_db_name;
		DbType = m_shop.db_loc_vend;
	}

	CDbReplication dbr(this,&DbName,DbType);
	// Soll Protokollfenster kommen ?
	if (IDOK != dbr.DoModal(m_shop.m_db_protokoll,m_shop.m_db_verbose,liveview)) return false;

    // falls sich der Connectstring geändert hat
	if (m_shop.m_destin && !liveview) { //Internet
		m_shop.m_db_name = DbName;
	} else { 
		m_shop.m_loc_db_name = DbName; 
	}	

	if (!liveview) { // kein liveview
		CCopyfilesDlg cf(&m_shop);
		cf.DoModal();
	}
	//Zeit der letzten Erstellung eintragen
	if (m_shop.m_destin && !liveview) { // FTP Kopieren
		m_shop.LastSaved = CUtil::GetModiTime();
		DelReset();
	} else {
		m_shop.LastSavedLoc = CUtil::GetModiTime();
		DelResetLokal();
	}

	SetModifiedFlag(TRUE); // Erstellungszeit
	
	return true;
}



void CIstoolDoc::OnUpdateKatalog(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnWebEinst() 
{
	CNewShop ns;
	ns.m_pPage2->m_startseite = m_shop.IndexName.GetFilename();
	ns.m_pPage2->m_webserver = m_shop.WebServer ;
	ns.m_pPage2->m_server_katalogverz = m_shop.CatalogOnServer ;
	ns.m_pPage2->m_server_cgibin = m_shop.CgiOnServer;
	ns.m_pPage2->m_server_cgibin_alias = m_shop.CgiOnSrvAlias;
	ns.m_pPage2->m_serverkatalogverz_asym=m_shop.CatalogOnServerAsym;

	ns.m_pPage2->my_auto  = m_shop.autoindex;
	ns.m_pPage2->my_auto2 = m_shop.autoindex2;

	ns.m_pPage3->m_webserver = m_shop.LocWebServer ;
	ns.m_pPage3->m_server_cgibin = m_shop.LocCgiOnServer;
	ns.m_pPage3->m_server_cgibin_alias = m_shop.LocCgiOnSrvAlias;

	ns.m_pPage3b->m_secure_webserver = m_shop.SecureWebServer;
	ns.m_pPage3b->m_crypt_on = m_shop.crypt_on;

    // Ursprung der LiveView relevanten Felder merken
    CString tmp_CatalogOnServer, tmp_CgiOnServer, tmp_LocWebServer;
    tmp_CatalogOnServer = m_shop.CatalogOnServer;
    tmp_CgiOnServer     = m_shop.CgiOnServer;
    tmp_LocWebServer    = m_shop.LocWebServer;
	
	if (ns.DoModal() != IDOK) {
		return;
	}
	m_shop.IndexName.SetFilename(ns.m_pPage2->m_startseite);
	m_shop.WebServer = ns.m_pPage2->m_webserver;
	m_shop.CatalogOnServer = ns.m_pPage2->m_server_katalogverz;
	m_shop.CgiOnServer = ns.m_pPage2->m_server_cgibin;
	m_shop.CgiOnSrvAlias = ns.m_pPage2->m_server_cgibin_alias;
	m_shop.autoindex  = ns.m_pPage2->my_auto;
	m_shop.autoindex2 =  ns.m_pPage2->my_auto2;
	m_shop.CatalogOnServerAsym = ns.m_pPage2->m_serverkatalogverz_asym;

	m_shop.LocWebServer = ns.m_pPage3->m_webserver;
	m_shop.LocCgiOnServer = ns.m_pPage3->m_server_cgibin;
	m_shop.LocCgiOnSrvAlias = ns.m_pPage3->m_server_cgibin_alias;
	m_shop.SecureWebServer = ns.m_pPage3b->m_secure_webserver;
	m_shop.crypt_on = ns.m_pPage3b->m_crypt_on;

	CUtil::m_isdecode = FALSE; // noch nicht decodiert

	SetModifiedFlag(TRUE);

    // wurde das Kataolgverzeichnis oder CGI-BIN geändert, LiveView neu starten
    if ( (tmp_CatalogOnServer != m_shop.CatalogOnServer) ||
         (tmp_CgiOnServer     != m_shop.CgiOnServer) ||
         (tmp_LocWebServer    != m_shop.LocWebServer)) {

    	if (p_liveviewpi) {
            TerminateProcess(p_liveviewpi->hProcess,0);

	        CloseHandle( p_liveviewpi->hProcess );
	        CloseHandle( p_liveviewpi->hThread );
	        delete p_liveviewpi;
            p_liveviewpi =  NULL;
        }

        Sleep(500);

	    CString Cgi;
	    if (!m_shop.LocCgiOnSrvAlias.IsEmpty())
		    Cgi = m_shop.LocCgiOnSrvAlias;
	    else
		    Cgi = m_shop.LocCgiOnServer;

	    CString port;
	    int i = m_shop.LocWebServer.Find(":",10);
	    if (i >= 10) {
		    port = m_shop.LocWebServer.Right(m_shop.LocWebServer.GetLength() - i - 1);
	    } else port = "80";

	    if (!(  Cpilotini::GetSPilotProfileString("liveview","status")==(CString)"off")) {
		    p_liveviewpi = CUtil::StartLiveView(m_shop.m_Catalog,
		    Cgi + "/",
		    m_shop.CatalogOnServer + "/",port);
	    }
    }
}

void CIstoolDoc::OnUpdateWebEinst(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}


void CIstoolDoc::OnUpdateLokalabl(CCmdUI* pCmdUI) 
{
   if (m_shop.m_LocalWeb.IsEmpty()) pCmdUI->Enable(FALSE);
   else  pCmdUI->Enable(TRUE);
}



void CIstoolDoc::WriteLists(CStdioFile* f, CString *str, int conv)
{
	CString buf,tmp;
	//Listen schreiben
    POSITION l = myalists.GetHeadPosition();
	while (l) { 
		CAList* pl = myalists.GetAt(l);
		if (conv) CUtil::HTMLConv(pl->GetDescription(),tmp);
		else tmp = pl->GetDescription(); 
		buf = "list" + SEP + pl->GetIdNr() + SEP + tmp + "\n";
				if (f != NULL) f->WriteString(buf);
				if (str != NULL) *str =  *str + buf; 
		myalists.GetNext(l);
	}
}

void CIstoolDoc::WriteSitem(CStdioFile* f, CString *str, int conv)
{
	CString buf,tmp;
	//Variantenartikel
	POSITION p = myitems.GetHeadPosition();
	while(p) {
		CItem* it = myitems.GetAt(p);
		if (!it->GetLink()) { 
			CSubItem *si = it->GetSubItem();
			while (si) { 
				CString r;
				if (conv) { //für online Katalog
					CUtil::HTMLConv(si->GetDescription(),tmp);
					buf = "sitm" + SEP + si->GetIdNr() + SEP + si->GetItemRef() + SEP + si->GetPrice() + SEP + tmp + "\n";
				}
				else { //für Sicherung
 					 tmp = si->GetDescription();
			  		 buf = "sitm" + SEP +  SEP + si->GetIdNr() + SEP
					   + tmp +  SEP + si->GetPrice()
					   + SEP  // pic
					   + SEP  // zusatz
					   + SEP  // Template
					   + SEP  // detailpic,
					   + SEP  // detailtext
					   + SEP  // Listbox1 
					   + SEP  // Listbox2
					   + SEP  // Steuer
					   + SEP + si->GetItemRef()
					   + SEP + "\n";
				}
				if (f != NULL) f->WriteString(buf);
				if (str != NULL) *str =  *str + buf; 
				si = si->GetNext();
			}
		}
		myitems.GetNext(p);
	}
}

CString CIstoolDoc::WriteDetail(CItem *it, CStdioFile* df) 
{
	CString buf,tmp;
	int pos = (int) df->GetPosition();
	if (it->GetTemplate().GetLength() > 3) {
	    buf = it->GetTemplate() + SEP + it->GetDetailPicture() + "\n";
		CUtil::HTMLConv(it->GetDetailText(),tmp);
		buf += tmp;
		if (df != NULL) df->WriteString(buf + "\n");
		buf.Format("%d",pos);
	} else buf= ""; // kein Detail
	return buf; //Position in der Datei
}

void CIstoolDoc::WriteCatalog(CPage *pp, CStdioFile* f, CStdioFile* df, int conv)
{
	CString buf;
	CString r,t,e1,e2,e3,e4;
 
	// catalog.dbs und fixed-Seite nicht schreiben
	if ( (!conv) && pp->isFixed() ) return;
	

/*	// ist es eine Seite im Lagerbereich
	CPage *pg = pp;
	while (pg->GetParent()) {
		pg=pg->GetParent();
	}
	// dann nur wenn Sie als OnlineSeite gekennzeichnet ist
	if (atoi(pg->GetPageRef()) < -1) {
		if ((pp->OnlineSeite) && (conv)) ; else return;
	}
*/	
	if (conv) CUtil::HTMLConv(pp->GetDescription(),r);
	else r = pp->GetDescription();

	if (conv) CUtil::HTMLConv(pp->GetTitel(),t);
	else t = pp->GetTitel();

	buf = "page" + SEP + pp->GetIdNr() + SEP + pp->GetPageRef() + SEP
				 + r + SEP + pp->GetTemplate()
				 + SEP + pp->GetPicture()
  			     + SEP + t 
				 + SEP + pp->GetIcon() + "\n";

	if (f != NULL) f->WriteString(buf);

	// items zu dieser Seite finden
	CItem* it = pp->GetItem();
	while (it) { // items schreiben
		CString r,detailpos,z;
		if (conv) CUtil::HTMLConv(it->GetDescription(),r);
		else r = it->GetDescription();
		
		// Zusatztext
		if (conv) CUtil::HTMLConv(it->GetZText(),z);
		else z = it->GetZText();

		// Ergaenzung
		if (conv) CUtil::HTMLConv(it->GetErgaenz1(),e1);
		else e1 = it->GetErgaenz1();

		if (conv) CUtil::HTMLConv(it->GetErgaenz2(),e2);
		else e2 = it->GetErgaenz2();

		CString ss;		ss.Format("%d",it->GetSteuersatz());

		buf = "item" + SEP + it->GetPageRef() + SEP + it->GetIdNr() + SEP
				   + r + SEP + it->GetPrice()
				   + SEP + it->GetPicture() + SEP + z;
		//Detailtext
		if (conv) { // optimiert für Katalog
			buf += SEP + ss;
			detailpos = WriteDetail(it,df); // Detail ins separates File
			if (detailpos.GetLength()) {
				buf += SEP + e1 + SEP + e2
					+ SEP + detailpos; 
				if (it->GetListbox2().GetLength()) {
						   buf += SEP + it->GetListbox1();
						   buf += SEP + it->GetListbox2();
				} else if (it->GetListbox1().GetLength()) 
						   buf += SEP + it->GetListbox1();
			} else { // keine Details
				if (e2.GetLength()) {
				   buf += SEP + e1;
				   buf += SEP + e2;
				} else  
				if (e1.GetLength()) {
				   buf += SEP + e1;
				}
			}

		}
		else { // für Sicherung
		    e3 = it->GetErgaenz3();
			e4 = it->GetErgaenz4();
			buf += SEP + it->GetTemplate()
				    +  SEP + it->GetDetailPicture()
					+  SEP + it->GetDetailText()
				    +  SEP + it->GetListbox1()
				    +  SEP + it->GetListbox2()
					+  SEP + ss
					+  SEP //Hauptartikel nich vorhanden
					+  SEP + e1 + SEP + e2 
					+  SEP + e3 + SEP + e4
                    +  SEP
					+ it->getStafm1() + SEP 
					+ it->getStafp1() + SEP 
					+ it->getStafm2() + SEP 
					+ it->getStafp2() + SEP 
					+ it->getStafm3() + SEP 
					+ it->getStafp3() + SEP 
					+ it->getStafm4() + SEP 
					+ it->getStafp4();
					// benutzerdefinierte Werte
					POSITION p = it->extra_attrib_data.GetHeadPosition();
					while (p) {
						CCatAttribData *ad = it->extra_attrib_data.GetAt(p);
						if (ad->np->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
							buf += SEP + ad->GetValue();
						}
						it->extra_attrib_data.GetNext(p);
					}
		}
		buf += "\n";
		if (f != NULL) f->WriteString(buf);
		it = it->GetNext();
	}
	//Seiten und Artikel schreiben	
	POSITION p = mypages.GetHeadPosition();
	while (p) { 
		CPage* pa = mypages.GetAt(p);
		if (pa->GetParent() == pp) {
				WriteCatalog(pa,f,df,conv);
		}
		mypages.GetNext(p);
	}
}

// für Schnellansicht
void CIstoolDoc::WritePage(CPage *pp, CString *str)
{
	CString buf;
	CString r,t;
	CUtil::HTMLConv(pp->GetDescription(),r);
	CUtil::HTMLConv(pp->GetTitel(),t);
	
	buf = "page" + SEP + pp->GetIdNr() + SEP + pp->GetPageRef() + SEP
				 + r + SEP + pp->GetTemplate()
				 + SEP + pp->GetPicture()
				 + SEP + t 
				 + SEP + pp->GetIcon() + "\n";

	buf.Replace((CString)"\r",(CString)""); // Cariage Return
	buf.Replace((CString)"\n",(CString)""); // Linefeeed

	*str =  *str + buf; 

	//Artikel finden	
	if (pp->GetItem() != 0) {
		CString r,z,e1,e2;
		// items zu dieser Seite finden
		CItem* it = pp->GetItem();
		while (it) { // items schreiben

			CUtil::HTMLConv(it->GetDescription(),r);
			
			// Zusatztext
			CUtil::HTMLConv(it->GetZText(),z);

			// Ergaenzung
			CUtil::HTMLConv(it->GetErgaenz1(),e1);
			CUtil::HTMLConv(it->GetErgaenz2(),e2);
			
			CString ss;
			ss.Format("%d",it->GetSteuersatz());

			buf = "item" + SEP + it->GetPageRef() + SEP + it->GetIdNr() + SEP
					   + r + SEP + it->GetPrice()
					   + SEP + it->GetPicture() + SEP + z + SEP + ss;
			buf += SEP + e1 + SEP + e2;

			buf.Replace((CString)"\r",(CString)""); // Cariage Return
			buf.Replace((CString)"\n",(CString)""); // Linefeeed

			// Deatil vorhanden
			if (it->GetTemplate().GetLength() > 3)	buf += SEP + "0\n";
			else buf += "\n";
			*str =  *str + buf; 
			it = it->GetNext();
		}	
	}
	// Seiten finden
	POSITION p = mypages.GetHeadPosition();
	while (p) { 
		CPage* pa = mypages.GetAt(p);
		if (pa->GetParent() == pp) {
			CString r,t;
			CUtil::HTMLConv(pa->GetTitel(),t);
			CUtil::HTMLConv(pa->GetDescription(),r);

			buf = "page" + SEP + pa->GetIdNr() + SEP + pa->GetPageRef() + SEP
				   + r + SEP + pa->GetTemplate()
				   + SEP + pa->GetPicture()
				   + SEP + t 
				 + SEP + pa->GetIcon()  +"\n";

			buf.Replace((CString)"\r",(CString)""); // Cariage Return
			buf.Replace((CString)"\n",(CString)""); // Linefeeed

			*str =  *str + buf; 
		}
		mypages.GetNext(p);
	}
}
// für Schnellansicht
void CIstoolDoc::WriteItem(CItem *it, CString *str)
{
	CString buf;

	CString r,d,z,e1,e2;
	CUtil::HTMLConv(it->GetDetailText(),d);
	CUtil::HTMLConv(it->GetDescription(),r);
	
	// Zusatztext
	CUtil::HTMLConv(it->GetZText(),z);

	// Ergaenzung
	CUtil::HTMLConv(it->GetErgaenz1(),e1);
	CUtil::HTMLConv(it->GetErgaenz2(),e2);
	
	CString ss;
	ss.Format("%d",it->GetSteuersatz());

	buf = "item" + SEP + it->GetPageRef() + SEP + it->GetIdNr() + SEP
			   + r + SEP + it->GetPrice()
			   + SEP + it->GetPicture() + SEP + z + SEP + ss;
	buf += SEP + e1 + SEP + e2;

	buf += SEP + d + SEP + it->GetListbox1() + SEP + it->GetListbox2() 
		  + SEP + it->GetTemplate() + SEP + it->GetDetailPicture();

	buf.Replace((CString)"\r",(CString)""); // Cariage Return
	buf.Replace((CString)"\n",(CString)""); // Linefeeed

	buf += "\n";
	*str = *str + buf;
	
	//Variantenartikel
	CSubItem *si = it->GetSubItem();
	while (si) { 
		CString r;
		buf = "sitm" + SEP + si->GetIdNr() + SEP + si->GetItemRef() + SEP + si->GetPrice() + SEP + si->GetDescription() + "\n";

		buf.Replace((CString)"\r",(CString)""); // Cariage Return
		buf.Replace((CString)"\n",(CString)""); // Linefeeed
		
		*str =  *str + buf; 
		si = si->GetNext();
	}
}

void CIstoolDoc::OnProjDarst()
{
	CPageSheet propSheet(&m_shop);
	if (!(IDOK==propSheet.DoModal())) return;
	WriteCgi(m_shop.logotext);  //Aktualisieren
	SetModifiedFlag(TRUE);
}

void CIstoolDoc::OnUpdateProjDarst(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}


void CIstoolDoc::WriteCgi(CString logo_text,CString navi_template,CString  order_template,CString cart_template,
						  CString merchack, CString emailmerchant,
						  CString custack, CString emailmerreply,
						  CString csubject, CString msubject, 
						  CString search_template, CString notfound_template,
						  CString showwk_template,
						  CString search_text,
						  CString errmsg_templ,
						  CString okmsg_templ,
						  BOOL positionenzaehlen,
						  BOOL keinwarenkorb,
						  CString jsmvars,
						  BOOL liveview)
{

	
	//links eintragen
	CString ldetail = m_shop.ConstructLink(CShop::M_DETAIL);
	CString linhalt = m_shop.ConstructLink(CShop::M_INHALT);
	CString lzurueck = m_shop.ConstructLink(CShop::M_ZURUECK);
	CString lbestellen = m_shop.ConstructLink(CShop::M_BESTELLEN);
	CString lsbestellen = m_shop.ConstructLink(CShop::M_SBESTELLEN);
	CString lwarenkorb = m_shop.ConstructLink(CShop::M_WARENKORB);
	CString lshowwkorb = m_shop.ConstructLink(CShop::M_SHOWWK);
	CString delwk =  m_shop.ConstructLink(CShop::M_DELWK);
	CString lwk_form =  m_shop.ConstructLink(CShop::M_WK_FORM);


	CString favhinzu =  m_shop.ConstructLink(CShop::M_FAVHINZU);
	CString favloesch =  m_shop.ConstructLink(CShop::M_FAVLOESCH);
	CString delart =  m_shop.ConstructLink(CShop::M_DELART);

	// Zuruecklink für Warenkorb
	CString lzurueck2 = m_shop.GetLinkZurueck2();

	CString lsuchen;
	lsuchen.LoadString(IDS_HSUCHEN); //Suchformular
	CUtil::ReplaceFirst(lsuchen,"iboshop.cgi",CC_iboshop);

	CString xlsuchen;
	xlsuchen.LoadString(IDS_XHSUCHEN); // XSuchen
	CUtil::ReplaceFirst(xlsuchen,"iboshop.cgi",CC_iboshop);

	CString llogin;
	llogin.LoadString(IDS_LLOGIN); //Login
	CUtil::ReplaceFirst(llogin,"iboshop.cgi",CC_iboshop);

	CString xlogin;
	xlogin.LoadString(IDS_XLOGIN); //XLogin
	CUtil::ReplaceFirst(xlogin,"iboshop.cgi",CC_iboshop);

	CString xfavaufr;
	xfavaufr.LoadString(IDS_XFAVAUFR); //Link fuer Favoriten aufrufen
	CUtil::ReplaceFirst(xfavaufr,"iboshop.cgi",CC_iboshop);

	CString xxpath;
	xxpath.LoadString(IDS_XXPATH); //Link fuer Favoriten aufrufen
	CUtil::ReplaceFirst(xxpath,"iboshop.cgi",CC_iboshop);
	
	try
	{
#define MAX_INFILES 8
#define ESD_FILE 7

		CString input[MAX_INFILES];
		input[0] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/iboshop.cgx";
		input[1] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibocart.px";
		input[2] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibodata.px";
		input[3] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibouser.px";
		input[4] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibossp.px";
		input[5] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibosb.px";
		input[6] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibopay.px";
		input[7] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Iboesd.px";

		CString output[MAX_INFILES];
		output[0] = m_shop.m_Catalog + "/" + CC_iboshop;
		output[1] = m_shop.m_Catalog + "/" + CC_ibocart;
		output[2] = m_shop.m_Catalog + "/" + CC_ibodata;
		output[3] = m_shop.m_Catalog + "/" + CC_ibouser;
		output[4] = m_shop.m_Catalog + "/" + CC_ibossp;
		output[5] = m_shop.m_Catalog + "/" + CC_ibosb;
		output[6] = m_shop.m_Catalog + "/" + CC_ibopay;
		output[7] = m_shop.m_Catalog + "/" + CC_iboesd;


//Strings für benutzerdefinierte Felder bilden Item und SubItem
		CString pre = CUtil::GetTablePrefix(this) + "ITEM." ;
		CString s_pre = CUtil::GetTablePrefix(this) + "SITM." ;

		BOOL firstvariant = TRUE;
		BOOL firstitem = TRUE;

		CString extitemname, extitemname_sql;
		CString extsitemname, extsitemname_sql;



		POSITION b = CItem::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstitem) {
					extitemname = "'" + an->name + "'";
					firstitem = FALSE;
				} else extitemname += ",'" + an->name + "'";
				extitemname_sql += ", " + pre + an->name;

				if (an->use_in_subitems) { // Feld auch für Variante
					if (firstvariant) {
						extsitemname = "'" + an->name + "'";
						firstvariant = FALSE;
					}
					else  extsitemname += ",'" + an->name + "'";
					extsitemname_sql += ", " + s_pre + an->name;
				}
			}
			CItem::extra_attrib_name.GetNext(b);
		}

//Strings für benutzerdefinierte Felder bilden ItemEx
		pre = CUtil::GetTablePrefix(this) + "ISCAT." ;
		CString extitemexname, extitemexname_sql;


		BOOL firstitemex = TRUE;
		b = CItemEx::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstitemex) {
					extitemexname = "'" + an->name + "'";
					firstitemex = FALSE;
				} else 	extitemexname += ",'" + an->name + "'";
				extitemexname_sql += ", " + pre + an->name;
			}
			CItemEx::extra_attrib_name.GetNext(b);
		}

//Strings für benutzerdefinierte Felder bilden User
		pre = CUtil::GetTablePrefix(this) + "USR." ;
		CString extusername, extusername_sql;

		BOOL firstuserex = TRUE;
		b = CUserData::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = CUserData::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstuserex) {
					extusername = "'" + an->name + "'";
					firstuserex = FALSE;
				} else 	extusername += ",'" + an->name + "'";
				extusername_sql += ", " + pre + an->name;
			}
			CUserData::extra_attrib_name.GetNext(b);
		}

		//Ersetzung für Lieferzonen ermitteln
/* Anzeigetext, Versandk, Zahlungk
$LZ{"0"} = ["DEUTSCHLAND",0-200:400-700,0.0];
$LZ{"2"} = ["EU",4.2,6.8];
$LZ{"4"} = ["SCHWEIZ",3.2,2.2];
@lzorder = (0,2,4);
$PZ{"1"} = [0,2,4]; # Nachnahme
$PZ{"2"} = [0,4]; # Kreditkarte
*/
		
		CString lzorder = "@lzorder = (";
		CString lieferzonentext;
		POSITION pos = myzonenlist.GetHeadPosition();
		int i = 1;
		while (pos) { 
			CLieferzone *l = myzonenlist.GetAt(pos);
			CString ln;

//			CString o = l->zuschlag.Format(); // COleCurrency 
//			CUtil::ReplaceFirst(o,(CString)",",(CString)".");

			CString o;
			for (int k=0; k < l->m_klassen.GetCount(); ++k) {
				CString pair;
				pair.Format("%d-%d",l->m_klassen[k],l->m_zuschlaege[k]); 
				o += pair + ":";
			}
			o = o.Left(o.GetLength() -1); // letzen ":" entfernen

			CString p = l->zkzuschlag.Format(); // COleCurrency 
			CUtil::ReplaceFirst(p,(CString)",",(CString)".");

			ln.Format("$LZ{%d} = [\"%s\",\"%s\",%s];\n",l->ZonenId,l->anzeige,o,p);
			lieferzonentext += ln;
			ln.Format("%d,",l->ZonenId);
			lzorder += ln;
			++i;
			myzonenlist.GetNext(pos);
		}
		// letztes Komma wegnehmen falls mindestens ein Eintrag erfolgt ist
		if (i > 1)	lzorder = lzorder.Left(lzorder.GetLength() - 1);

		lzorder += ");\n";

		lieferzonentext += lzorder;

		// Zuordnung Zahlungskosten Lieferzonen ermitteln
		pos = myaufschlaglist.GetHeadPosition();
		while (pos) { 
			CAufschlag * a = myaufschlaglist.GetAt(pos);
			CString ln;
			int count =  a->lieferzonen.GetSize();
			if (count) {
				ln.Format("$PZ{%d} = [%d",a->AufschlagId,a->lieferzonen[0]);

				for (int i =1; i < count; ++i) {
					CString tmp;
					tmp.Format(",%d",a->lieferzonen[i]);
					ln += tmp;
				}
				ln += "];\n";
				lieferzonentext += ln;
			}
			myaufschlaglist.GetNext(pos);
		}
//		AfxMessageBox(lieferzonentext);


		// Ersetzung für Content String für ESD
		CString contentstr;
		CString ext;
		CString test;
		int extc = 1;
		do {
			ext.Format("ext%d",extc);
			test  = Cpilotini::GetProjectProfileString("content-type",ext);
			if (test.GetLength()) {
				contentstr += "push(@mime,\"" + test + "\");\n" ;
			}
			++extc;
		} while (test.GetLength());


		for(int n = 0; n < MAX_INFILES;++n) {
			BOOL compile = TRUE;
			if (n == ESD_FILE) {
				compile = CUtil::LicenseGetESD(m_shop.WebServer,m_shop.LicenseKey);
			}
			if (! compile) continue; //überspringen

			CStdioFile* fr = new CStdioFile(input[n],CFile::modeRead | CFile::typeText );
			CStdioFile* fw = new CStdioFile(output[n],CFile::modeCreate | CFile::modeWrite | CFile::typeText );
			//relative Pfade auf Server

			CString HTTPCgi;
			CString cpre = "../";
			if (m_shop.m_destin && !liveview) { //Internet
				 if (!m_shop.CgiOnSrvAlias.IsEmpty()) 
					HTTPCgi = m_shop.CgiOnSrvAlias;
				 else { // kein Alias
	  			    HTTPCgi = m_shop.CgiOnServer;
					if (m_shop.CgiOnServer.IsEmpty()) {
						 AfxMessageBox("Geben Sie ein Internet CGI-Verzeichnis an !\n");
						 fr->Close();fw->Close();
						 delete fr; delete fw;
						 return;
					}
				 }
                 // immer auf den cgi-path beziehen
 				 for(int i=0;i < m_shop.CgiOnServer.GetLength();++i) {
						if (m_shop.CgiOnServer[i] == '/') 
							cpre = cpre +"../";
				 }
			} else  {	 //lokal
				if (!m_shop.LocCgiOnSrvAlias.IsEmpty()) {
					HTTPCgi = m_shop.LocCgiOnSrvAlias;
					for(int i=0;i < m_shop.LocCgiOnSrvAlias.GetLength();++i) {
						if (m_shop.LocCgiOnSrvAlias[i] == '/') 
							cpre = cpre +"../";
					}
				} else {  // kein Alias
					if (m_shop.LocCgiOnServer.IsEmpty()) {
						 AfxMessageBox("Geben Sie ein lokales CGI-Verzeichnis an !\n");
						 fr->Close();fw->Close();
						 delete fr; delete fw; 
						 return;
					}
					HTTPCgi = m_shop.LocCgiOnServer;
					for(int i=0;i < m_shop.LocCgiOnServer.GetLength();++i) {
						if (m_shop.LocCgiOnServer[i] == '/') 
							cpre = cpre +"../";
					}
				}
			}
			CString spre = "../";
			for(int i=0;i < m_shop.CatalogOnServer.GetLength();++i) {
				if (m_shop.CatalogOnServer[i] == '/') 
					spre = spre +"../";
			}
				
			CString port;
			int k = m_shop.LocWebServer.Find(":",10);
			if (k >= 10) {
				port = m_shop.LocWebServer.Right(m_shop.LocWebServer.GetLength() - k - 1);
			} else port = "";

			CString res;
			GetRessources(res);
			CString scatlang;
			GetSubcatLang(scatlang);


			CString l;
			int line  = 0;
			while (fr->ReadString(l)) {
				++line;
#ifndef _DEBUG
				if (line > 10) {
					if (l.GetLength() > 0)
						if (l[0] =='#')     // Kommentarzeilen entfernen 
						continue;
				}
#endif
				if (l.Find('!') >= 0) {
					// ABSSCRIPT_HOME wegen unterschiedlicher Behandlung von JScript frame.location
					// muß der absolute Pfad angegeben werden
					if (m_shop.m_destin && !liveview) { //Internet
						CUtil::ReplaceFirst(l,"!SERVER!",m_shop.WebServer);
						CUtil::ReplaceFirst(l,"!SECSERVER!",m_shop.SecureWebServer);
						CUtil::ReplaceFirst(l,"!ABSSECSCRIPT_HOME!",m_shop.SecureWebServer + '/' + HTTPCgi);
						CUtil::ReplaceFirst(l,"!ABSSCRIPT_HOME!",m_shop.WebServer + '/' + HTTPCgi);
					} else {  //lokal
						if (liveview)
							if (port.IsEmpty())
								CUtil::ReplaceFirst(l,"!SERVER!","http://127.0.0.1");
							else
								CUtil::ReplaceFirst(l,"!SERVER!","http://127.0.0.1:" + port);
						else
							CUtil::ReplaceFirst(l,"!SERVER!",m_shop.LocWebServer);
						CUtil::ReplaceFirst(l,"!SECSERVER!",m_shop.SecureWebServer);
						CUtil::ReplaceFirst(l,"!ABSSCRIPT_HOME!",m_shop.LocWebServer + '/' + HTTPCgi);
						CUtil::ReplaceFirst(l,"!ABSSECSCRIPT_HOME!",m_shop.SecureWebServer + '/' + HTTPCgi);
					}

					{   // Layout berücksichtigen
						CString temps;
						if (m_shop.ShopLayout < m_shop.LO_BASIC) {
							CUtil::ReplaceFirst(l,"!WKTARGET!","TARGET=cart");
							temps.LoadString(IDS_WKACTION);
							CUtil::ReplaceFirst(temps,"iboshop.cgi",CC_iboshop); 
						} else {
							CUtil::ReplaceFirst(l,"!WKTARGET!","");
							temps.LoadString(IDS_WKACTION2);
							CUtil::ReplaceFirst(temps,"iboshop.cgi",CC_iboshop);
						}
						CUtil::ReplaceFirst(l,"!WKACTION!",temps);

						temps.LoadString(IDS_FAVACTION);
						CUtil::ReplaceFirst(temps,"iboshop.cgi",CC_iboshop);
						CUtil::ReplaceFirst(l,"!FAVACTION!",temps);

						temps.LoadString(IDS_DELFAVACT);
						CUtil::ReplaceFirst(temps,"iboshop.cgi",CC_iboshop);
						CUtil::ReplaceFirst(l,"!DELFAVACT!",temps);

						if (m_shop.ShopLayout == m_shop.LO_BASIC) 
							CUtil::ReplaceFirst(l,"!CATTARGET!","");
						else
							CUtil::ReplaceFirst(l,"!CATTARGET!","TARGET=main");

					}
					CUtil::ReplaceFirst(l,"!CATALOG_BASE!",m_shop.CatalogOnServer);
					CUtil::ReplaceFirst(l,"!SCRIPT_HOME!",spre + HTTPCgi);

					if (m_shop.CatalogOnServerAsym.GetLength() > 0)
						CUtil::ReplaceFirst(l,"!CATALOG_HOME!",m_shop.CatalogOnServerAsym);
					else
						CUtil::ReplaceFirst(l,"!CATALOG_HOME!",cpre + m_shop.CatalogOnServer);

                    // für Static Builder
					if (m_shop.CatalogOnServerAsym.GetLength() > 0) {
						// hier muss dass Static-Verzeichnis Parallel zum Catalog liegen 
						// mit Endung "_s"
						// m_sb_folder muss der relative Pfad vom CGI-Alias zum statischen 
						// Katalogverz. sein
						CString s = "$g_sdirurl = '" +  m_shop.m_sb_folder + "'; $g_sdir = $catalog_home . '_s';";
						CUtil::ReplaceFirst(l,"!STATDIR!",s);
					} else {
						// Hier ist m_sb_folder der relative Pfad von WWW-Root
						CString s =	"$g_sdirurl = '" + cpre + m_shop.m_sb_folder + "'; $g_sdir = $g_sdirurl;"; 
						CUtil::ReplaceFirst(l,"!STATDIR!",s);
					}
                    CString sb;
                    sb.Format("$linkliste = %d;",m_shop.m_sb_linkliste);
                    CUtil::ReplaceFirst(l,"!SB_LINK!",sb);
                    CUtil::ReplaceFirst(l,"!SB_SNR!",m_shop.m_sb_index_seiten_nr);
                    CUtil::ReplaceFirst(l,"!SB_AUTO2!",m_shop.m_sb_autoindex2);
                    CUtil::ReplaceFirst(l,"!SB_AUTO2DIR!",m_shop.m_sb_index_folder);
                    
					CUtil::ReplaceFirst(l,"!CART_TEMPL!",cart_template);
// obsolet			CUtil::ReplaceFirst(l,"!ORDER_TEMPL!",order_template);
 					CUtil::ReplaceFirst(l,"!MERCHACK!",merchack);
					CUtil::ReplaceFirst(l,"!EMAILMERCHANT!",emailmerchant);
					CUtil::ReplaceFirst(l,"!CUSTACK!",custack);
					CUtil::ReplaceFirst(l,"!EMAILMERREPLY!",emailmerreply);
					CUtil::ReplaceFirst(l,"!NAVI_TEMPL!",navi_template);
//	2.10			CUtil::ReplaceFirst(l,"!SHOWWK_TEMPL!",showwk_template);


					CUtil::ReplaceFirst(l,"!LDETAIL!",ldetail);
					CUtil::ReplaceFirst(l,"!LINHALT!",linhalt);
					CUtil::ReplaceFirst(l,"!LZURUECK!",lzurueck);
					CUtil::ReplaceFirst(l,"!LZURUECK2!",lzurueck2);
					CUtil::ReplaceFirst(l,"!LBESTELLEN!",lbestellen);
					CUtil::ReplaceFirst(l,"!LSBESTELLEN!",lsbestellen);
					CUtil::ReplaceFirst(l,"!LWARENKORB!",lwarenkorb);
					CUtil::ReplaceFirst(l,"!LWK_FORM!",lwk_form);
					CUtil::ReplaceFirst(l,"!LSHOWWK!",lshowwkorb);
					CUtil::ReplaceFirst(l,"!WKLOESCHEN!",delwk);

					CUtil::ReplaceFirst(l,"!LFAVHINZU!",favhinzu);
					CUtil::ReplaceFirst(l,"!LFAVLOESCH!",favloesch);
					CUtil::ReplaceFirst(l,"!LDELART!",delart);


					CUtil::ReplaceFirstQuote(l,"!CSUBJECT!",csubject);
					CUtil::ReplaceFirstQuote(l,"!MSUBJECT!",msubject);

					CString fstr;

					CUtil::ReplaceDecimal(l,"!SHIPLIMIT!",m_shop.m_VersandKBis);
					CUtil::ReplaceDecimal(l,"!SHIPAMMOUNT!",m_shop.m_VersandKBetrag);

					CUtil::ReplaceDecimal(l,"!MINDERLIMIT!",m_shop.m_MinderKBis);
					CUtil::ReplaceDecimal(l,"!MINDERAMMOUNT!",m_shop.m_MinderKBetrag);

					CUtil::ReplaceDecimal(l,"!DISCOUNTLIMIT!",m_shop.m_RabattAb);
					CUtil::ReplaceDecimal(l,"!DISCOUNT!",m_shop.m_RabattSatz);
					CUtil::ReplaceDecimal(l,"!UST!",m_shop.m_UstSatz);
					CUtil::ReplaceDecimal(l,"!UST2!",m_shop.m_UstSatz2);
					CUtil::ReplaceDecimal(l,"!UST3!",m_shop.m_UstSatz3);
					CUtil::ReplaceFirst(l,"!USTIMMERANZEIGEN!",m_shop.m_ust_immer_anz);
					CString tstr;
					CUtil::HTMLConv(m_shop.m_UstText,tstr);
					CUtil::ReplaceFirst(l,"!USTTEXT!",tstr);
					CUtil::ReplaceFirst(l,"!USTNETTO!",m_shop.m_ust_netto_preise);

					CUtil::ReplaceFirst(l,"!RABATTIMMERANZEIGEN!",m_shop.m_rabatt_immer_anz);
					CUtil::HTMLConv(m_shop.m_RabattText,tstr);
					CUtil::ReplaceFirst(l,"!RABATTTEXT!",tstr);

					CUtil::ReplaceFirst(l,"!VERSANDIMMERANZEIGEN!",m_shop.m_versandk_immer_anz);
					CUtil::HTMLConv(m_shop.m_VersandKText,tstr);
					CUtil::ReplaceFirst(l,"!VERSANDTEXT!",tstr);

					CUtil::ReplaceFirst(l,"!MINDERIMMERANZEIGEN!",m_shop.m_minderk_immer_anz);
					CUtil::HTMLConv(m_shop.m_MinderKText,tstr);
					CUtil::ReplaceFirst(l,"!MINDERTEXT!",tstr);

					CUtil::ReplaceFirst(l,"!LICENSEKEY2!",CUtil::GetOldLicenseKey(m_shop.WebServer,m_shop.LicenseKey)/31917);
					if ( m_shop.crypt_on) {
						CUtil::ReplaceFirst(l,"!LICENSEKEY!",CUtil::GetOldLicenseKey(m_shop.WebServer,m_shop.LicenseKey));
					} else {
						CUtil::ReplaceFirst(l,"!LICENSEKEY!","0");
					}
					CUtil::ReplaceFirst(l,"!WFORMATSTR!",m_shop.wformatstr);
					CUtil::ReplaceFirst(l,"!WHAUPT!",m_shop.HauptWaehrung);
					CUtil::ReplaceFirst(l,"!WALT!",m_shop.AltWaehrung);
					CUtil::ReplaceDecimal(l,"!WUMRECHNUNG!",m_shop.wumrechnung);

					CUtil::ReplaceFirst(l,"!VAKTUELL!",VERSION);

                    // sre Erweiterung für Logotext 17.02.2003
                    // Werte für die Shopstatistik, letzte Aktualisierung: Datum, Uhrzeit, Anzahl Artikel
                    // ermitteln und im logo-Text ersetzen
                    CTime ti = CTime::GetCurrentTime();
                    // Datum
                    CUtil::ReplaceFirst(logo_text,"$date",ti.Format("%d.%m.%y"));
                    // Uhrzeit
                    CUtil::ReplaceFirst(logo_text,"$time",ti.Format("%H:%M"));
                    // Summe: Anzahl Artikel und Varianten im Shop
                    int count = myitems.GetCount();
                    count += mysubitems.GetCount();
                    CUtil::ReplaceFirst(logo_text,"$items",count);
                    // Versionsnummer übergeben 
                    CString akt_version;
                    akt_version.Format("<a class=sp_version_link href=http://www.shoppilot.de target=_new>ShopPilot Enterprise %s</a>", VERSION);
   					CUtil::ReplaceFirst(logo_text,"$version",akt_version);
                    // Fertiger Logotext
					CUtil::ReplaceFirstQuote(l,"!LOGOTEXT!",logo_text);

					CUtil::ReplaceFirst(l,"!PERL!",Cpilotini::GetProjectProfileString("cgi","perl"));
					CUtil::ReplaceFirst(l,"!SENDMAIL!",Cpilotini::GetProjectProfileString("cgi","sendmail"));
					CUtil::ReplaceFirst(l,"!CARTDIR!",Cpilotini::GetProjectProfileString("cgi","cart"));
					CUtil::ReplaceFirst(l,"!LOGDIR!",Cpilotini::GetProjectProfileString("cgi","logdir"));
				
					CUtil::ReplaceFirst(l,"!LSUCHEN!",lsuchen); 
					CUtil::ReplaceFirst(l,"!XLSUCHEN!",xlsuchen);
					CUtil::ReplaceFirst(l,"!LLOGIN!",llogin);
					CUtil::ReplaceFirst(l,"!XLOGIN!",xlogin);
					CUtil::ReplaceFirst(l,"!XFAVAUFR!",xfavaufr);
					CUtil::ReplaceFirst(l,"!XXPATH!",xxpath);

// 2.10					CUtil::ReplaceFirst(l,"!SEARCH_TEMPL!",search_template);
// 2.10					CUtil::ReplaceFirst(l,"!NOTFOUND_TEMPL!",notfound_template);
					CUtil::ReplaceFirst(l,"!LOGOTEXT!",logo_text);
					if (m_shop.zusatzinmail) CUtil::ReplaceFirst(l,"!ZUSATZINMAIL!","1");
					else CUtil::ReplaceFirst(l,"!ZUSATZINMAIL!","0");
					CUtil::ReplaceFirst(l,"!SEARCHFLAGS!",search_text);
					CUtil::ReplaceFirst(l,"!IBOSHOP!",CC_iboshop);
					
					CUtil::ReplaceFirst(l,"!LIFEDAYS!",Cpilotini::GetProjectProfileString("cgi","lifedays"));
					CUtil::ReplaceFirst(l,"!SESSTIMEOUT!",Cpilotini::GetProjectProfileString("cgi","session-timeout"));
					
					CString cookie = Cpilotini::GetProjectProfileString("cgi","user_cookie_expires");

					if (!cookie.IsEmpty()) cookie = "expires=" + cookie;
					CUtil::ReplaceFirst(l,"!EXPIRES!",cookie);

					CString t; t.Format("%d",(int) positionenzaehlen);
					CUtil::ReplaceFirst(l,"!POSITIONENZAEHLEN!",t);
					t.Format("%d",(int) keinwarenkorb);
					CUtil::ReplaceFirst(l,"!KEINWARENKORB!",t);
	
					CUtil::ReplaceFirst(l,"!LB_DEFAULT!",m_shop.lb_default);  // Listboxdefault					

					CString ConnectStr;
					int db_type;
					if (m_shop.m_destin && !liveview)  { //Internet
						ConnectStr = m_shop.m_db_name;
						db_type = m_shop.db_vend;
					} else {
						ConnectStr = m_shop.m_loc_db_name;
						db_type = m_shop.db_loc_vend;
					}
					// DB Server ist nicht Web-Server
					CString ConStr = CUtil::GetConnectDB(ConnectStr,m_shop.m_destin);
					if (m_shop.m_destin && !liveview)  { //Internet
						CString  ExtServer = Cpilotini::GetProjectProfileString("database","external-server");
						if (ExtServer.GetLength() > 3) ConStr = ConStr + ":" + ExtServer;
					}

					CUtil::ReplaceFirst(l,"!DB_DB!" ,ConStr);

					CUtil::ReplaceFirst(l,"!DB_UID!",CUtil::GetConnectUserId(ConnectStr,db_type));
					CUtil::ReplaceFirst(l,"!DB_PWD!",CUtil::GetConnectPwd(ConnectStr,db_type));
					CUtil::ReplaceFirst(l,"!PREFIX!",CUtil::GetTablePrefix(this));
					CUtil::ReplaceFirst(l,"!EXTITEMNAME!",extitemname);
					CUtil::ReplaceFirst(l,"!EXTITEMNAME_QRY!",extitemname_sql);

					CUtil::ReplaceFirst(l,"!EXTSITEMNAME!",extsitemname);
					CUtil::ReplaceFirst(l,"!EXTSITEMNAME_QRY!",extsitemname_sql);

					CUtil::ReplaceFirst(l,"!EXTITEMEXNAME!",extitemexname);
					CUtil::ReplaceFirst(l,"!EXTITEMEXNAME_QRY!",extitemexname_sql);

					CUtil::ReplaceFirst(l,"!EXTUSERNAME!",extusername);
					CUtil::ReplaceFirst(l,"!EXTUSERNAME_QRY!",extusername_sql);					
					
					CUtil::ReplaceFirst(l,"!LIEFERZONEN!",lieferzonentext);

// 2.10					CUtil::ReplaceFirst(l,"!FEHLERSEITE!",errmsg_templ);
// 2.10					CUtil::ReplaceFirst(l,"!OKSEITE!",okmsg_templ);

					//paysafecard
					CUtil::ReplaceFirst(l,"!PSCMERCHID!",Cpilotini::GetProjectProfileString("paysafecard","merchantid"));
					CUtil::ReplaceFirst(l,"!PSCCONFDIR!",Cpilotini::GetProjectProfileString("paysafecard","config"));
					CString psccurency = m_shop.HauptWaehrung;
					if (m_shop.HauptWaehrung == "DM") { // DM ist kein Währunszeichen
						psccurency = "DEM";
					}
					if (m_shop.HauptWaehrung == "€") { // EUROzeichen ist kein Währungszeichen
						psccurency = "EUR";
					}
					CUtil::ReplaceFirst(l,"!PSCCURENCY!",psccurency);

					//IClear
					CUtil::ReplaceFirst(l,"!ICSHOPID!",Cpilotini::GetProjectProfileString("iclear","shopid"));

					//SAFERPAY
					CUtil::ReplaceFirst(l,"!SPACCOUNTID!",Cpilotini::GetProjectProfileString("saferpay","accountid"));
					CUtil::ReplaceFirst(l,"!SPDESCRIPTION!",Cpilotini::GetProjectProfileString("saferpay","description"));
				
					//WORLDPAY
					CUtil::ReplaceFirst(l,"!WPINSTID!",Cpilotini::GetProjectProfileString("worldpay","instid"));
					CUtil::ReplaceFirst(l,"!WPDESC!",Cpilotini::GetProjectProfileString("worldpay","description"));
					CUtil::ReplaceFirst(l,"!WPMODE!",Cpilotini::GetProjectProfileString("worldpay","mode"));

					CUtil::ReplaceFirst(l,"!JSMVARS!",jsmvars);

					//Gutschein
					CUtil::ReplaceFirst(l,"!KZGS!",Cpilotini::GetProjectProfileString("voucher","prefix"));

					// Suche Preisbereich
					if (m_shop.m_destin && !liveview) { //Internet
						CUtil::ReplaceFirst(l,"!PRICERANGE!",m_shop.db_sql_pricerange[m_shop.db_vend]);
					} else {
						CUtil::ReplaceFirst(l,"!PRICERANGE!",m_shop.db_sql_pricerange[m_shop.db_loc_vend]);
					} 

					// DB Vendor
					if (m_shop.m_destin && !liveview) { //Internet
						CUtil::ReplaceFirst(l,"!DBVEND!",m_shop.db_vend_name[m_shop.db_vend]);
					} else {
						CUtil::ReplaceFirst(l,"!DBVEND!",m_shop.db_vend_name[m_shop.db_loc_vend]);
					} 

					CString logstr;
					if (Cpilotini::GetProjectProfileString("cgi","logflock") == "on")
						logstr.LoadString(IDS_LOGFLOCK_ON);
					else 
						logstr.LoadString(IDS_LOGFLOCK_OFF);

					CUtil::ReplaceFirst(l,"!LOGLOCK!",logstr);

					if (!m_shop.m_catcss) { //standardfunktion
						CUtil::ReplaceFirst(l,"!CATCSS1!","&nbsp;");
						CUtil::ReplaceFirst(l,"!CATCSS2!","<br>");
					} else { //Formatierung mit CSS
						CUtil::ReplaceFirst(l,"!CATCSS1!","");
						CUtil::ReplaceFirst(l,"!CATCSS2!","");
					}
					CUtil::ReplaceFirst(l,"!CONTENT-TYPE!",contentstr);


						// Definitionen für tabs im HTML
					CString tmp = (CString)"\""  + m_shop.m_fileTab_left.filename + "\",\"" +  
						m_shop.m_fileTab_left_a.filename + "\",\"" +
						m_shop.m_fileTab_topleft.filename + "\",\"" +
						m_shop.m_fileTab_topleft_a.filename + "\",\"" +
						m_shop.m_fileTab_top.filename + "\",\"" +
						m_shop.m_fileTab_top_a.filename + "\",\"" +
						m_shop.m_fileTab_topright.filename + "\",\"" +
						m_shop.m_fileTab_topright_a.filename + "\",\"" +
						m_shop.m_fileTab_right.filename + "\",\"" +
						m_shop.m_fileTab_right_a.filename + "\",\"" +
						m_shop.m_strTabBgcolor + "\",\"" +
						m_shop.m_strTabBgcolor_a + "\",\"" +
						m_shop.m_strTabFontname + "\",\"" +
						m_shop.m_strTabFontname_a + "\",\"" +
						m_shop.m_strTabFontsize + "\",\"" +
						m_shop.m_strTabFontsize_a + "\",\"" +
						m_shop.m_strTabFontcolor + "\",\"" +
						m_shop.m_strTabFontcolor_a + "\",\"" +
						// Neue Werte (height, width-left, width-right)
						m_shop.m_strTabHeight + "\",\"" +
						m_shop.m_strTabWidthLeft + "\",\"" +
						m_shop.m_strTabWidthRight + (CString)"\"";
						CUtil::ReplaceFirst(l,"!TABDEF!",tmp);

// ab hier 2.10
						CUtil::ReplaceFirst(l,"!RESSOURCES!",res);
						CUtil::ReplaceFirst(l,"!SCATLANG!",scatlang);

						CUtil::ReplaceDecimal(l,"!KUNDEAUTO!",m_shop.kundeauto?1:0);
						CUtil::ReplaceDecimal(l,"!STARTKDNR!",m_shop.startkdnr);
						CUtil::ReplaceDecimal(l,"!STARTBSTNR!",m_shop.startbstnr);
						CUtil::ReplaceDecimal(l,"!HDLWERLB!",m_shop.haendlerwechsel_erlauben?1:0);

				}
//				l= Translate(l);
				fw->WriteString(l + "\n");

			}
			fr->Close();
			fw->Close();
 		    delete fr; delete fw; 
		}
	}
	catch( CFileException* e )
	{
		e->ReportError();
//		CString str;
//		str.Format("Konnte Datei %s nicht erstellen\n Fehlercode: %d",e->m_strFileName,e->m_cause);
//		AfxMessageBox(str,MB_ICONEXCLAMATION);
	}

}

/*CString CIstoolDoc::Translate (CString l) {
    if (l.Find('%') >= 0) {
		POSITION p = texts.GetHeadPosition();
		while (p) {
			CTextObj* t = texts.GetAt(p);
			CUtil::ReplaceFirst(l,"%" + t->ident + "%",t->text);
			texts.GetNext(p);
		}
	}
	return l;
}*/


void CIstoolDoc::GetRessources(CString &res) {
	CString line;
	POSITION p = texts.GetHeadPosition();
	while (p) {
		CTextObj* t = texts.GetAt(p);
		line.Format("$RES{'%d-%s'}=\"%s\";\n",t->lang,t->ident,t->text); 
		res += line;
		texts.GetNext(p);
	}
}

//S prachliste für alle Subkataloge erstellen
// Beispeil für 6 Subkataloge und 4 Sprachen
// $SCATLANG = (1,3,2,0,0,0);
void CIstoolDoc::GetSubcatLang(CString &scatlang) {
	scatlang = "@SCATLANG = (";

	CString lname[MAXLANG + 1];
	CString lfile[MAXLANG + 1];

	lname[0] = Cpilotini::GetProjectProfileString("language","lang1");
	lfile[0] = Cpilotini::GetProjectProfileString("language","file1");
	lname[1] = Cpilotini::GetProjectProfileString("language","lang2");
	lfile[1] = Cpilotini::GetProjectProfileString("language","file2");
	lname[2] = Cpilotini::GetProjectProfileString("language","lang3");
	lfile[2] = Cpilotini::GetProjectProfileString("language","file3");
	lname[3] = Cpilotini::GetProjectProfileString("language","lang4");
	lfile[3] = Cpilotini::GetProjectProfileString("language","file4");
	lname[4] = Cpilotini::GetProjectProfileString("language","lang5");
	lfile[4] = Cpilotini::GetProjectProfileString("language","file5");
	lname[5] = Cpilotini::GetProjectProfileString("language","lang6");
	lfile[5] = Cpilotini::GetProjectProfileString("language","file6");
	
		
	POSITION p = mysubcatalogs.GetHeadPosition();
	int i = 1;
	while (p) {
		CSubCatalog* sub = mysubcatalogs.GetAt(p);
		BOOL found = FALSE;
		for (int i=MAXLANG; i >= 0; --i) {
			if ( (lname[i].GetLength() > 0) && (lfile[i].GetLength() > 0) ) {
				if (lname[i] == sub->langname) {
					CString temp;
					temp.Format("%d,",i);
					scatlang += temp;
					i++;
					found = TRUE;
					break;
				}
			}
		}
		if (!found) 
			scatlang += "0,"; // Standardsprache 
		mysubcatalogs.GetNext(p);
	}
	// letzes Komma wegmachen, wenn mindestens eine Sprache über Subcat eingetragen wurde
	if (i > 1)	scatlang = scatlang.Left(scatlang.GetLength() -1);

	scatlang += ");\n";
}




#include "SQLtoDataObj.h"

void CIstoolDoc::OnOption() 
{
	COptionTree sheet(this);

	CString l = "INSERT INTO PAYADD (PAYID ,SID ,PRICE,PRICELIMIT,PRICEAD) VALUES (343434,'eins','zwei', 'a', 56)";
	SQLtoDataObj* sdo = new SQLtoDataObj(this);
	sdo->Create(l);
	delete sdo;

	l = "UPDATE ITEM SET SID=87 , PGID= '423324', PRICE= '232.32' WHERE ITEMID = 'D34_5'";
	sdo = new SQLtoDataObj(this);
	sdo->Create(l);
	delete sdo;

	
	if (sheet.DoModal(OP_ERSTELLEN) == IDOK) {
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateOption(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnInterwebsite() 
{
	OnCommonWebsite(FALSE);
	if (m_shop.m_sb_auto && CUtil::LicenseGetStaticBuilder(m_shop.WebServer,m_shop.LicenseKey) ) {
		CSBuilderDlg dlg(this);
		dlg.m_verzeichnis = m_shop.m_sb_folder;
		dlg.StartSB();
	}
}

void CIstoolDoc::OnUpdateWebsite(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (!m_shop.m_destin));
}

void CIstoolDoc::OnUpdateInterwebsite(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (m_shop.m_destin));
}

void CIstoolDoc::OnInsertfile() 
{
	CInsertFileDlg ifdlg(this);
	ifdlg.DoModal();
}

void CIstoolDoc::OnUpdateInsertfile(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

// OnlineDaten einlesen
// nur ein StatObj
void CIstoolDoc::OnNewStat() 
{
	if (mystats.IsEmpty()) { 
		CStatObj* x = new CStatObj();
		x->Create(this);
		mystats.AddTail(x);
	}
	else { //aktualisieren
 		CStatObj* y = mystats.GetTail();
		y->Create(this);
	}
	SetModifiedFlag(TRUE);
	UpdateAllViews(NULL);
}

void CIstoolDoc::OnUpdateNewStat(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (m_shop.m_destin));
}

void CIstoolDoc::OnHFaq() 
{
	CString doc = "http://www.shoppilot.de/service_-_technisch.html";
	m_pHTMLView->navigate(doc);
	
}

void CIstoolDoc::OnHLizenzeingeben() 
{
	CLizenzDlg dlg;
	CString tmp = m_shop.WebServer;
	tmp.MakeLower();
	if (!tmp.Find("http://")) //http am Anfang
		tmp = tmp.Right(tmp.GetLength() -7);
	dlg.m_domain = tmp;
	dlg.m_lizenzschluessel = m_shop.LicenseKey;
	if (dlg.DoModal() == IDOK) {
		m_shop.LicenseKey = dlg.m_lizenzschluessel;
		CUtil::m_isdecode = FALSE; // noch nicht decodiert
	}
}

void CIstoolDoc::OnHlizenzkeyAnfordern() 
{
	CString doc = "http://www.shoppilot.de/lizenz_anfordern.html";
	m_pHTMLView->navigate(doc);
	
}

void CIstoolDoc::OnUpdateHLizenzeingeben(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnDelStat() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* so = mystats.GetHead();
	if (so->mysitems.IsEmpty()) return;
	CString s;
	s.Format("%d",so->mysitems.GetCount());
	if (IDYES ==AfxMessageBox("Sind Sie sicher, dass Sie\n alle Statistikdaten (" + s 
		+ " Einträge)\n löschen wollen ?",
			MB_YESNO| MB_ICONQUESTION)) {
		CWaitCursor cur;
		POSITION i = so->mysitems.GetHeadPosition();
		while (i) {
			CStatItem* si = so->mysitems.GetAt(i);
			delete si;
			so->mysitems.GetNext(i);
		}
//		AfxMessageBox("Speicher freigegben",MB_YESNO);
		so->mysitems.RemoveAll();
//		AfxMessageBox("remove All",MB_YESNO);
		UpdateAllViews(NULL);
//		AfxMessageBox("Update Views",MB_YESNO);
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateDelStat(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
	
}

void CIstoolDoc::OnDelOrder() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* so = mystats.GetHead();
	if (so->myorders.IsEmpty()) return;
	if (IDYES ==AfxMessageBox("Sind Sie sicher, dass Sie\n alle Aufträge löschen wollen ?",
			MB_YESNO| MB_ICONQUESTION)) {
		POSITION i = so->myorders.GetHeadPosition();
		while (i) {
			COrderItem* oi = so->myorders.GetAt(i);
			delete oi;
			so->myorders.GetNext(i);
		}
		so->myorders.RemoveAll();
		UpdateAllViews(NULL);
		SetModifiedFlag(TRUE);
	}	
}

void CIstoolDoc::OnUpdateDelOrder(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnWaehrung() 
{
	CWaehrungDlg dlg(&m_shop);
	if (dlg.DoModal() == IDOK) {
		WriteCgi(m_shop.logotext);  //Aktualisieren
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateWaehrung(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnEditlist() 
{
	CEditList dlg(this);
	dlg.DoModal();
}	

void CIstoolDoc::OnUpdateEditlist(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
	
}

void CIstoolDoc::OnFileImport() 
{
	FileImport dlg(this);
	if (dlg.DoModal() == IDOK) {
		InitDataLinks();
		WriteCgi(m_shop.logotext);	// das erste CGI für Schnellansicht erzeugen
		m_DocIsOpen=TRUE;
		UpdateAllViews(NULL);
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateFileImport(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnProjeigen() 
{
	CProjekteigenschaften dlg(this);
	dlg.DoModal();
}

void CIstoolDoc::OnUpdateProjeigen(CCmdUI* pCmdUI) 
{
}

void CIstoolDoc::OnSprache() 
{
	CSprache dlg(this);
	if (dlg.DoModal() == IDOK) {
		

	}
}

void CIstoolDoc::OnUpdateSprache(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnShopdatenExportAuftrag() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* y = mystats.GetTail();
	y->ExportAuftrag(this);
}

void CIstoolDoc::OnShopdatenExportStatistik() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* y = mystats.GetTail();
	y->ExportStatistik(this);
}

void CIstoolDoc::OnUpdateShopdatenExportAuftrag(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnUpdateShopdatenExportStatistik(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}


void CIstoolDoc::OnDateiImportdatenbankImport() 
{
	od_tabselect dlg(this);
	dlg.m_art =	 m_shop.od_table_artikel;
	dlg.m_kat =	 m_shop.od_table_seiten;
	dlg.m_lis =	 m_shop.od_table_listen;
	dlg.m_db_name = m_shop.od_database;
	dlg.m_loeschen = m_shop.artikel_bei_import_loeschen;
	dlg.m_radio = m_shop.m_cat_import_mode;
	dlg.m_izu = m_shop.m_zeilenumbruch;

	if (dlg.DoModal() == IDOK) {
		m_shop.od_table_artikel = dlg.m_art;
		m_shop.od_table_seiten  = dlg.m_kat;
		m_shop.od_table_listen  = dlg.m_lis;
		m_shop.od_database = dlg.m_db_name;
		m_shop.artikel_bei_import_loeschen = dlg.m_loeschen;
		m_shop.m_cat_import_mode = dlg.m_radio;
		m_shop.m_zeilenumbruch = dlg.m_izu;

		InitDataLinks();
		WriteCgi(m_shop.logotext);	// das erste CGI für Schnellansicht erzeugen
		m_DocIsOpen=TRUE;
		UpdateAllViews(NULL);
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnDateiImportdatenbankImport_User() 
{
	od_tabselect_user dlg(this);
	dlg.m_userrec =	 m_shop.od_table_userrec;
	dlg.m_db_name =  m_shop.od_database;
	dlg.m_radio   =  m_shop.m_user_import_mode;
	if (dlg.DoModal() == IDOK) {
		m_shop.od_table_userrec = dlg.m_userrec;
		m_shop.od_database = dlg.m_db_name;
		m_shop.m_user_import_mode = dlg.m_radio; 
		m_DocIsOpen=TRUE;
		UpdateAllViews(NULL);
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnDateiSubkatImport() 
{
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	CSubCatalog* subcat = (CSubCatalog*) d->GetSubCatPtr();
	if (subcat) {
		od_tabselect_subcat dlg(this,subcat);
		dlg.m_subcattab = subcat->od_table_subcat;
		dlg.m_db_name =  m_shop.od_database;
		dlg.m_radio = subcat->m_subcat_import_mode;
		dlg.m_izu = subcat->m_zeilenumbruch;
		if (dlg.DoModal() == IDOK) {
			subcat->m_subcat_import_mode = dlg.m_radio;
			subcat->od_table_subcat = dlg.m_subcattab;
			subcat->m_subcat_import_mode = dlg.m_radio;
			subcat->m_zeilenumbruch = dlg.m_izu;
			UpdateAllViews(NULL);
			SetModifiedFlag(TRUE);
		}
	}
}

void CIstoolDoc::OnUpdateDateiSubkatImport(CCmdUI* pCmdUI) {
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	CSubCatalog* subcat = (CSubCatalog*) d->GetSubCatPtr();
	pCmdUI->Enable(subcat==NULL ? false : true);
}





void CIstoolDoc::OnUpdateDateiImportdatenbankImport(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnUpdateDateiImportdatenbankImport_User(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnDateiImportdatenbankNeuedatenquelle() 
{
	CDatabase Database;
	if (Database.Open(NULL,FALSE,TRUE)) {
			m_shop.od_database = Database.GetConnect();
	}
	Database.Close();
}

void CIstoolDoc::OnUpdateDateiImportdatenbankNeuedatenquelle(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}


void CIstoolDoc::OnBearbeitenEinstellung() 
{
	COptionTree EinstSheet(this);
	if (EinstSheet.DoModal(OP_SONSTIGE) == IDOK) {

	}
}

void CIstoolDoc::OnUpdateBearbeitenEinstellung(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(TRUE);
}

void CIstoolDoc::OnProjektLogo() 
{

	COptionTree sheet(this);
	if (sheet.DoModal(OP_PROJEKT) == IDOK) {
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateProjektLogo(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);	
}

void CIstoolDoc::OnDateiNeueslayout() 
{
	NeuesLayoutDlg dlg(this);
	if (dlg.DoModal() == IDOK) {
		UpdateAllViews(NULL);
	}	
}

void CIstoolDoc::OnUpdateDateiNeueslayout(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);	
}

BOOL CIstoolDoc::myfilesaveas()
{
	return DoSave(NULL);
}

void CIstoolDoc::UpdateLinkData()
{
	POSITION i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		if (it->GetLink()){
			CItem *si = FindSourceItem(it);
			CString str = (CString)"Artikel" + si->GetIdNr() + "\n";
			int i = AfxMessageBox(str,MB_ICONEXCLAMATION|MB_YESNO);
			if (i == IDYES) {
				// Eigenschaften kopieren
			}
		} 	
		myitems.GetNext(i);
	}
}

//Items suchen die Quelle eines Links sind
CItem* CIstoolDoc::FindSourceItem(CItem *ti)
{
	POSITION i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		if ((strcmp(it->GetIdNr(),ti->GetIdNr()) == 0) && !it->GetLink()){
			return(it);
		} 	
		myitems.GetNext(i);
	}
	return NULL;
}

void CIstoolDoc::OnIdErstellenLive() 
{
	// Neu seit: HTMLEditor
	pMFRAME->SetFocus();
	
	// Ende neu
	if (OnCommonWebsite(TRUE)) {
		CString doc = m_shop.GetStartupString(m_shop.lv_index_datei, m_shop.lv_logoff, m_shop.lv_haendler);

#ifdef _DEBUG
		AfxMessageBox(doc);
#endif
		m_pHTMLView->navigate(doc);
	}

	pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
}

void CIstoolDoc::OnUpdateIdErstellenLive(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}


void CIstoolDoc::OnShopdatenExportSuch() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* y = mystats.GetTail();
	y->ExportSuch(this);
}

void CIstoolDoc::OnUpdateShopdatenExportSuch(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnDelSearch() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* so = mystats.GetHead();
	if (so->mysearch.IsEmpty()) return;
	CString s;
	s.Format("%d",so->mysearch.GetCount());
	if (IDYES ==AfxMessageBox("Sind Sie sicher, dass Sie\n alle Suchdaten (" + s 
		+ " Einträge)\n löschen wollen ?",
			MB_YESNO| MB_ICONQUESTION)) {
		CWaitCursor cur;
		POSITION i = so->mysearch.GetHeadPosition();
		while (i) {
			CStatSearch *si = so->mysearch.GetAt(i);
			delete si;
			so->mysearch.GetNext(i);
		}
		so->mysearch.RemoveAll();
		UpdateAllViews(NULL);
		SetModifiedFlag(TRUE);
	}

}

void CIstoolDoc::OnUpdateDelSearch(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnUpdateStartBrowser(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(TRUE);	
}

void CIstoolDoc::OnStartBrowser() 
{
	HKEY hParamKey;
	if (RegOpenKeyEx(HKEY_CLASSES_ROOT, 
	   "htmlfile\\shell\\open\\command", 
	   0, 
	   KEY_READ, 
	   &hParamKey) != ERROR_SUCCESS)
	{
		AfxMessageBox("Kein Standard Browser gefunden",MB_ICONEXCLAMATION);
		return;
	}

    DWORD cb = _MAX_PATH;
    char buffer[_MAX_PATH];
    RegQueryValueEx(hParamKey,"", 0, 0, (LPBYTE) &buffer, &cb);
	RegCloseKey(hParamKey);
//	AfxMessageBox(buffer,MB_ICONEXCLAMATION);
	CString buf;
	buf = buffer;
	int i = 0;
	while (i < buf.GetLength()) {
		if (buf.GetAt(i) == '"') {
			int k = i + 1;
			while (k < buf.GetLength()) {
				if (buf.GetAt(k) == '"') break;
				++k;
			}
			i = k;
			break;
		}
		if (buf.GetAt(i) == ' ') {--i; break;}
		++i;
	}
	CString cmd = buf.Left(i+1);
//	AfxMessageBox(cmd,MB_ICONEXCLAMATION);
	cmd.Remove('"');
	CString url = m_pHTMLView->GetLocationURL();  
//	AfxMessageBox(url,MB_ICONEXCLAMATION);
	_spawnl( _P_NOWAIT,cmd,"browser",url,NULL);
}

void CIstoolDoc::OnErstellenDatenbank() 
{
	CDatenbankErstellen dlg(this,&m_shop.m_db_name,m_shop.db_vend);
	if (dlg.DoModal() == IDOK) {;
		DelReset(); // Del Statements löschen
		m_shop.LastSaved = 0;
		SetModifiedFlag(TRUE);
		m_shop.datenbankschema_veraendert_remote = FALSE;
	}	
}


void CIstoolDoc::DelReset() {
	POSITION p1,p2;
	p1 = CDelItem::mydellist.GetHeadPosition();
    while (p1) {
		CDelItem *i = CDelItem::mydellist.GetAt(p1);
		p2 = p1;
		i->remote = 0;
		CDelItem::mydellist.GetNext(p1);
		if (!i->local) {
			CDelItem::mydellist.RemoveAt(p2);
			delete i;
		}
	}
	p1 = CDelItemEx::mydellist.GetHeadPosition();
    while (p1) {
		CDelItemEx *i = CDelItemEx::mydellist.GetAt(p1);
		p2 = p1;
		i->remote = 0;
		CDelItemEx::mydellist.GetNext(p1);
		if (!i->local) {
			CDelItemEx::mydellist.RemoveAt(p2);
			delete i;
		}
	}
	p1 = CDelSItem::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelSItem *i = CDelSItem::mydellist.GetAt(p1);
		i->remote = 0;
 		p2 = p1;
		CDelSItem::mydellist.GetNext(p1);
		if (!i->local) {
			CDelSItem::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelSItemEx::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelSItemEx *i = CDelSItemEx::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelSItemEx::mydellist.GetNext(p1);
		if (!i->local) {
			CDelSItemEx::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelUser::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelUser *i = CDelUser::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelUser::mydellist.GetNext(p1);
		if (!i->local) {
			CDelUser::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelHaendler::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelHaendler *i = CDelHaendler::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelHaendler::mydellist.GetNext(p1);
		if (!i->local) {
			CDelHaendler::mydellist.RemoveAt(p2);
			delete i;
		}	
	}

	p1 = CDelAufschlag::mydellist.GetHeadPosition();
	while (p1) 
	{
	CDelAufschlag *i = CDelAufschlag::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelAufschlag::mydellist.GetNext(p1);
		if (!i->local) {
			CDelAufschlag::mydellist.RemoveAt(p2);
			delete i;
		}	
	}

	p1 = CDelOrderItem::mydellist.GetHeadPosition();
	while (p1) 
	{
	CDelOrderItem *i = CDelOrderItem::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelOrderItem::mydellist.GetNext(p1);
		if (!i->local) {
			CDelOrderItem::mydellist.RemoveAt(p2);
			delete i;
		}	
	}

	p1 = CDelHaendlerAufschlag::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelHaendlerAufschlag *i = CDelHaendlerAufschlag::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelHaendlerAufschlag::mydellist.GetNext(p1);
		if (!i->local) {
			CDelHaendlerAufschlag::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelPage::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelPage *i = CDelPage::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelPage::mydellist.GetNext(p1);
		if (!i->local) {
			CDelPage::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelPageEx::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelPageEx *i = CDelPageEx::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelPageEx::mydellist.GetNext(p1);
		if (!i->local) {
			CDelPageEx::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	SetModifiedFlag(TRUE);
}

void CIstoolDoc::DelResetLokal() {
	POSITION p1,p2;
	p1 = CDelItem::mydellist.GetHeadPosition();
    while (p1) {
		CDelItem *ix = CDelItem::mydellist.GetAt(p1);
		p2 = p1;
		ix->local = 0;
		CDelItem::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelItem::mydellist.RemoveAt(p2);
			delete ix;
		}
	}
	p1 = CDelItemEx::mydellist.GetHeadPosition();
    while (p1) {
		CDelItemEx *ix = CDelItemEx::mydellist.GetAt(p1);
		p2 = p1;
		ix->local = 0;
		CDelItemEx::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelItemEx::mydellist.RemoveAt(p2);
			delete ix;
		}
	}
	p1 = CDelSItem::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelSItem *ix = CDelSItem::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelSItem::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelSItem::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}

	p1 = CDelSItemEx::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelSItemEx *ix = CDelSItemEx::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelSItemEx::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelSItemEx::mydellist.RemoveAt(p2);
			delete ix;
		}	
	} 
	p1 = CDelUser::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelUser *ix = CDelUser::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelUser::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelUser::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelFormObj::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelFormObj *ix = CDelFormObj::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelFormObj::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelFormObj::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelHaendler::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelHaendler *ix = CDelHaendler::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelHaendler::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelHaendler::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelAufschlag::mydellist.GetHeadPosition();
	while (p1) 
	{
	CDelAufschlag *ix = CDelAufschlag::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelAufschlag::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelAufschlag::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}

	p1 = CDelOrderItem::mydellist.GetHeadPosition();
	while (p1) 
	{
	CDelOrderItem *ix = CDelOrderItem::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelOrderItem::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelOrderItem::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}

	p1 = CDelHaendlerAufschlag::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelHaendlerAufschlag *ix = CDelHaendlerAufschlag::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelHaendlerAufschlag::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelHaendlerAufschlag::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelPage::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelPage *ix = CDelPage::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelPage::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelPage::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelPageEx::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelPageEx *ix = CDelPageEx::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelPageEx::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelPageEx::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
}

void CIstoolDoc::OnUpdateErstellenDatenbank(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (m_shop.m_destin));
}

void CIstoolDoc::OnErstellenDatenbankLokal() 
{
	CDatenbankErstellen dlg(this,&m_shop.m_loc_db_name,m_shop.db_loc_vend);
	if (dlg.DoModal() == IDOK) {;
		m_shop.LastSavedLoc = 0;
		DelResetLokal(); // Del Statements löschen
		SetModifiedFlag(TRUE);
		m_shop.datenbankschema_veraendert_local = FALSE;
	}	
}

void CIstoolDoc::OnUpdateErstellenDatenbankLokal(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (!m_shop.m_destin));	
}

void CIstoolDoc::OnDatenbankOptionen() 
{
	COptionTree	dlg(this);
	
	if (dlg.DoModal(OP_DATENBANK) == IDOK) {
		SetModifiedFlag(TRUE);
	}	
}

void CIstoolDoc::OnUpdateDatenbankOptionen(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);	
}


void CIstoolDoc::ReadjustSubkatalog() { //richtige Reihenfolge erzwingen

	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	CSubCatalog* subcat = (CSubCatalog*) d->GetSubCatPtr();
	if (!subcat) return;

	POSITION p = myitems.GetHeadPosition();
	while (p) {
		CItem* it = myitems.GetAt(p);
		CItemEx* nextex = it->itemexroot;
//		if (it->GetLink()) goto nextitem;
		while (nextex) { // an den Anfang setzen
			if (nextex->subcatid == subcat->subcatid) {
				if (nextex != it->itemexroot) { //steht schon vorne ?
					if (nextex->prev) 
						nextex->prev->next = nextex->next; // ausketten
					if (nextex->next) 
						nextex->next->prev = nextex->prev; // ausketten
					// einketten
					nextex->prev = NULL;
					nextex->next = it->itemexroot;
					nextex->next->prev = nextex;
					it->itemexroot = nextex;
				}
			}
			nextex = nextex->next;
		}
//nextitem:
		myitems.GetNext(p);
	}

	p = mypages.GetHeadPosition();
	while (p) {
		CPage* pg = mypages.GetAt(p);
		CPageEx* nextex = pg->pageexroot;
		while (nextex) { // an den Anfang setzen
			if (nextex->subcatid == subcat->subcatid) {
				if (nextex != pg->pageexroot) { //steht schon vorne ?
					if (nextex->prev) 
						nextex->prev->next = nextex->next; // ausketten
					if (nextex->next) 
						nextex->next->prev = nextex->prev; // ausketten
					// einketten
					nextex->prev = NULL;
					nextex->next = pg->pageexroot;
					nextex->next->prev = nextex;
					pg->pageexroot = nextex;
				}
			}
			nextex = nextex->next;
		}
		mypages.GetNext(p);
	}
	p = mysubitems.GetHeadPosition();
	while (p) {
		CSubItem* su = mysubitems.GetAt(p);
		CSubItemEx* nextex = su->subitemexroot;
		while (nextex) { // an den Anfang setzen
			if (nextex->subcatid == subcat->subcatid) {
				if (nextex != su->subitemexroot) { //steht schon vorne ?
					if (nextex->prev) 
						nextex->prev->next = nextex->next; // ausketten
					if (nextex->next) 
						nextex->next->prev = nextex->prev; // ausketten
					// einketten
					nextex->prev = NULL;
					nextex->next = su->subitemexroot;
					nextex->next->prev = nextex;
					su->subitemexroot = nextex;
				}
			}
			nextex = nextex->next;
		}
		mysubitems.GetNext(p);
	}
}



void CIstoolDoc::OnSelchangeSubkatalog() 
{
	ReadjustSubkatalog();
	UpdateAllViews(NULL);
}

void CIstoolDoc::OnDateiSubkatalogLoeschen() 
{
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	CSubCatalog* subcat = (CSubCatalog*) d->GetSubCatPtr();
	if (!subcat) return;
	int scatId = subcat->subcatid;
	if (AfxMessageBox("Sind Sie sicher, dass Sie den Subkatalog \"" + subcat->name +
					"\" löschen wollen",MB_YESNO | MB_ICONQUESTION) != IDYES) return;

	POSITION p = myitems.GetHeadPosition();
	while (p) {
		CItem* it = myitems.GetAt(p);
		CItemEx* nextex = it->itemexroot; 
		nextex->Delete(&(it->itemexroot),it->GetIdNr(),it->GetPageRef());
		delete nextex;
		myitems.GetNext(p);
	}

	p = mypages.GetHeadPosition();
	while (p) {
		CPage* pg = mypages.GetAt(p);
		CPageEx* nextex = pg->pageexroot;
		if (nextex) {  nextex->Delete(&(pg->pageexroot),pg->GetIdNr());
					   delete nextex;
					}
		mypages.GetNext(p);
	}

	p = mysubitems.GetHeadPosition();
	while (p) {
		CSubItem* si = mysubitems.GetAt(p);
		CSubItemEx* nextex = si->subitemexroot;
		nextex->Delete(&(si->subitemexroot),si->GetIdNr());
		delete nextex;
		mysubitems.GetNext(p);
	}
	
	d->RemoveSubcat((void*) subcat);

	p = mysubcatalogs.Find(subcat);
	delete subcat;
	subcat = NULL;
	mysubcatalogs.RemoveAt(p);
	p = myitems.GetHeadPosition();
	if (p) {
		CItem* it =  myitems.GetAt(p);
		// nächsten Subcat selektieren
		if (it->itemexroot) { 
			p = mysubcatalogs.GetHeadPosition();
			while (p) {
				CSubCatalog* s = mysubcatalogs.GetAt(p);
				if (s->subcatid == it->itemexroot->subcatid) {
					 d->SetSelect((void*) s);
					 break;
				}
				mysubcatalogs.GetNext(p);
			}
		}
	}

	p = myhaendlerlist.GetHeadPosition();
	while(p) {
		CHaendlerData* hl = myhaendlerlist.GetAt(p);
		for (int i = 0; i < hl->subcatids.GetCount(); ++i) {
			if (hl->subcatids[i] == scatId) {
				hl->subcatids.RemoveAt(i);
				break;
			}
		}
		myhaendlerlist.GetNext(p);
	}

	SetModifiedFlag(TRUE);
	UpdateAllViews(NULL);
}


void CIstoolDoc::OnDateiSubkatalogUmbenenne() 
{
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	CSubCatalog* subcat = (CSubCatalog*) d->GetSubCatPtr();
	if (!subcat) return;

	CSubCatalogNeuDlg dlg(this,subcat,"Subkatalog ändern");
	dlg.m_name = subcat->name;
	if (dlg.DoModal() != IDOK) return; 
	subcat->name = dlg.m_name;
	d->RenameSubcat(subcat);
	SetModifiedFlag(TRUE);
	UpdateAllViews(NULL);

}



void CIstoolDoc::OnDateiSubkatNeu() 
{
	if (mysubcatalogs.GetCount() >= CUtil::LicenseGetSubCats(m_shop.WebServer,m_shop.LicenseKey))  {
			CUtil::ShowInvalidLicense();
			return;
	}

	CSubCatalog *s = new CSubCatalog();

	CSubCatalogNeuDlg dlg(this,s,"Neuen Subkatalog anlegen");
	if (dlg.DoModal() != IDOK) return; 

	// neue Subcat id als Maximum bestimmen
	POSITION i = mysubcatalogs.GetHeadPosition();
	int maxid = 0;
	while (i) {
		CSubCatalog* sub = mysubcatalogs.GetAt(i);
		if (maxid < sub->subcatid) { //Subcat als Identifikation
			maxid = sub->subcatid; }
		mysubcatalogs.GetNext(i);
	}

	s->name = dlg.m_name;
	++maxid;
	s->subcatid = maxid;
	mysubcatalogs.AddTail(s);

	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	CString nr;
	nr.Format("%2d - %s (%s)",s->subcatid,s->name,s->langname);
	d->insertCombo((void*)s,nr);
	// für alle Pages und Items Ex Hinzufügen
	i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		CItemEx* ex = new CItemEx(&(it->itemexroot));
		ex->subcatid = maxid; //Identifikation
		myitems.GetNext(i);
	}
	POSITION p = mypages.GetHeadPosition();
	while (p) {
		CPage* pg = mypages.GetAt(p);
		CPageEx* ex = new CPageEx(&(pg->pageexroot));
		//sollen auf jeden Fall sichtbar sein
		if ((pg->GetType() == CPage::DPT_CART) ||
			(pg->GetType() == CPage::DPT_MESSAGE) ||
			(pg->GetType() == CPage::DPT_SEARCH))
		{
		     ex->Sethidden(FALSE,pg->GetIdNr());
		}
		ex->subcatid = maxid; //Identifikation
		mypages.GetNext(p);
	}

	p = mysubitems.GetHeadPosition();
	while (p) {
		CSubItem* si = mysubitems.GetAt(p);
		CSubItemEx* ex = new CSubItemEx(&(si->subitemexroot));
		ex->subcatid = maxid; //Identifikation
		mysubitems.GetNext(p);
	}

	// Benutzerdefinierten datenfelder hinzufügen
	i = myitems.GetHeadPosition();
	while(i) {
 		CItem *it = myitems.GetAt(i);
		CItemEx* ie = it->itemexroot;
		POSITION pan = CItemEx::extra_attrib_name.GetHeadPosition();
		while (pan) {
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(pan);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				CCatAttribData *ad	= new CCatAttribData(an);
				ad->np =an;
				ie->extra_attrib_data.AddTail(ad); //geändert Schulz
			}
			CItem::extra_attrib_name.GetNext(pan);
		}
		myitems.GetNext(i);
	}
	SetModifiedFlag(TRUE);

}

//Eingabe der benutzerdefinierten Felder für Artikel
void CIstoolDoc::OnProjBddArtikel() 
{
	CBddDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;
}


void CIstoolDoc::OnUpdateProjBddArtikel(CCmdUI* pCmdUI) 
{
	// TODO: Code für die Befehlsbehandlungsroutine zum Aktualisieren der Benutzeroberfläche hier einfügen
}

//Eingabe der benutzerdefinierten Felder für Subkatalog Artikel
void CIstoolDoc::OnProjBddSubcArtikel() 
{
	CBddExDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;	
}

void CIstoolDoc::OnUpdateProjBddSubcArtikel(CCmdUI* pCmdUI) 
{
	// TODO: Code für die Befehlsbehandlungsroutine zum Aktualisieren der Benutzeroberfläche hier einfügen
}

//Eingabe der benutzerdefinierten Felder für Benutzer
void CIstoolDoc::OnProjBddUser() 
{
	CBddUsrDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;	
}

void CIstoolDoc::OnUpdateProjBddUser(CCmdUI* pCmdUI) 
{
	// TODO: Code für die Befehlsbehandlungsroutine zum Aktualisieren der Benutzeroberfläche hier einfügen
}


// wird aus istoolapp bei entsprechenden Cmdln switches augerufen
BOOL CIstoolDoc::AutoHandler(int mode) {
	// Datenbank Import
	if (mode & CMyCmdLineInfo::AutoImport) {
		m_shop.myMsgBox("start import from external database");
		auto_import = true;
		OnDateiImportdatenbankImport();
		auto_import = false;
	}
	// Datenbank Import mit Löschen
	if (mode & CMyCmdLineInfo::AutoImportSubcats) {
		m_shop.myMsgBox("start import subcats from external database");
		auto_import = true;
		OnDateiSubkatAllImport();
		auto_import = false;
	}
	// Datenbank Neuanlegen 
	if (mode & CMyCmdLineInfo::AutoNewDB) {
		m_shop.myMsgBox("start create database");
		OnErstellenDatenbank();
	}
	// nach Produktions Datenbank replizieren
	if (mode & CMyCmdLineInfo::AutoUpdate) {
		m_shop.myMsgBox("start production database update");
		OnWebsite();
	}
	// Logfile einlesen
	if (mode & CMyCmdLineInfo::AutoDownload) {
		m_shop.myMsgBox("start download shop data");
		OnNewStat();
	}
	//Auftragsdaten exportieren
	if (mode & CMyCmdLineInfo::AutoExport) {
		m_shop.myMsgBox("start export order data");
		OnShopdatenExportAuftrag();
	}
	//Datei sichern
	if (mode & CMyCmdLineInfo::AutoSave) {
		OnFileSave();
		m_shop.myMsgBox("start save project data");
	}
	m_shop.myMsgBox("end of auto mode");
	return true;
};


void CIstoolDoc::OnFileSave() 
{
	m_pMListView->saveListHeader();

	CIstoolKundenSView *view = (CIstoolKundenSView*) pMFRAME->GetView(MF_VIEW_ISTOOLKUNDENSVIEW);
	view->m_pIstoolKundenListView->saveListHeader();
	SaveSheets();
	CDocument::OnFileSave();

	AfxBeginThread(ThreadMakeBackup,m_pathname.GetBuffer(256));

}

void CIstoolDoc::OnFileSaveAs() 
{
	m_pMListView->saveListHeader();

	CIstoolKundenSView *view = (CIstoolKundenSView*) pMFRAME->GetView(MF_VIEW_ISTOOLKUNDENSVIEW);
	view->m_pIstoolKundenListView->saveListHeader();
	SaveSheets();

	CDocument::OnFileSaveAs();
}

// für Versionsupdate
void CIstoolDoc::AddSubItemEx() {
	POSITION p = mysubcatalogs.GetHeadPosition();
	while (p) 
	{
		CSubCatalog *s = (CSubCatalog*) mysubcatalogs.GetAt(p);
		POSITION sp = mysubitems.GetHeadPosition();
		while (sp) 
		{
			CSubItem *su = mysubitems.GetAt(sp);
			CSubItemEx* ex = new CSubItemEx(&(su->subitemexroot));
			ex->subcatid = s->subcatid; //Identifikation
			mysubitems.GetNext(sp);
		}
		mysubcatalogs.GetNext(p);
	}
}

//Verknüpfung zu Artikel vorhanden ?
BOOL CIstoolDoc::isLinkToItem(CItem* x) {
	//Verknüpfungen selbst nicht berücksichtigen
	if (x->GetLink()) return false;

	POSITION sp = myitems.GetHeadPosition();
	CString Id = x->GetIdNr();
	while (sp) 
	{
		CItem *it = myitems.GetAt(sp);
		if ((Id == (CString) it->GetIdNr()) && (it->GetLink())) {
			return true;
		}
		myitems.GetNext(sp);
	}
	return false;
}


//Konfiguration und Aufruf des SBuilders
void CIstoolDoc::OnSBuilder() 
{
	CSBuilderDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;
	SetModifiedFlag(TRUE);

	if (IDYES == AfxMessageBox("Static Builder jetzt starten ?",MB_YESNO)) {
		OnCommonWebsite(FALSE);
		dlg.StartSB();
	}
}

void CIstoolDoc::OnUpdateSBuilder(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (m_shop.m_destin) && CUtil::LicenseGetStaticBuilder(m_shop.WebServer,m_shop.LicenseKey));
}

void CIstoolDoc::OnViewFormatToolbar() {
	CIstoolApp* a = (CIstoolApp*)AfxGetApp();
	ASSERT(a);
	if (a->m_toolbarStates.HTMLToolbar) {
		((CMainFrame*)AfxGetMainWnd())->EnableFormatToolbar(false);
		a->m_toolbarStates.HTMLToolbar = false;
	} else {
		((CMainFrame*)AfxGetMainWnd())->EnableFormatToolbar(true);
		a->m_toolbarStates.HTMLToolbar = true;
	}
}

void CIstoolDoc::OnUpdateViewFormatToolbar(CCmdUI* pCmdUI) {
	pCmdUI->SetCheck((int) ((CIstoolApp*)AfxGetApp())->m_toolbarStates.HTMLToolbar);
}


void CIstoolDoc::OnViewToolbar() 
{
	CIstoolApp* a = (CIstoolApp*)AfxGetApp();
	ASSERT(a);
	if (a->m_toolbarStates.MainToolbar) {
		((CMainFrame*)AfxGetMainWnd())->EnableMainToolbar(false);
		a->m_toolbarStates.MainToolbar = false;
	} else {
		((CMainFrame*)AfxGetMainWnd())->EnableMainToolbar(true);
		a->m_toolbarStates.MainToolbar = true;
	}
}

void CIstoolDoc::OnUpdateViewToolbar(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck((int) ((CIstoolApp*)AfxGetApp())->m_toolbarStates.MainToolbar);
}

void CIstoolDoc::OnViewStatusBar() 
{
	CIstoolApp* a = (CIstoolApp*)AfxGetApp();
	ASSERT(a);
	if (a->m_toolbarStates.Statusleiste) {
		((CMainFrame*)AfxGetMainWnd())->EnableStatusBar(false);
		a->m_toolbarStates.Statusleiste = false;
	} else {
		((CMainFrame*)AfxGetMainWnd())->EnableStatusBar(true);
		a->m_toolbarStates.Statusleiste = true;
	}
}

void CIstoolDoc::OnUpdateViewStatusBar(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck((int) ((CIstoolApp*)AfxGetApp())->m_toolbarStates.Statusleiste);
}

// noch nicht abgespeicherte Änderungen sichern
void CIstoolDoc::SaveSheets() {

	CView *view = pMFRAME->GetView(MF_VIEW_RIGHTVIEWKUNDEN);
	((CIstoolRVKunden*) view)->SaveSheet();

	view = pMFRAME->GetView(MF_VIEW_RIGHTVIEW);
	((CIstoolRightView*) view)->m_pArtikelView->SaveSheet();

	view = pMFRAME->GetView(MF_VIEW_RIGHTVIEWSUBKAT);
	((CIstoolRVSubkat*) view)->SaveSheet();

}


void CIstoolDoc::OnDateiSubkatAllImport() 
{
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;

	CSubCatalog *subc_save, *subcat;
	subc_save = (CSubCatalog *) d->GetSubCatPtr();
	subcat = subc_save;
	
	POSITION p = mysubcatalogs.Find(subc_save);

	while (true)   
	{
		if (subcat) {
			od_tabselect_subcat dlg(this,subcat);
			dlg.m_subcattab = subcat->od_table_subcat;
			dlg.m_db_name =  m_shop.od_database;
			dlg.m_radio = subcat->m_subcat_import_mode;
			dlg.DoModal();
		}
		mysubcatalogs.GetNext(p);
		if (p) {
			subcat = (CSubCatalog*) mysubcatalogs.GetAt(p);		
			d->SetSelect(subcat);
		} else {
			p = mysubcatalogs.GetHeadPosition();
			subcat = (CSubCatalog*) mysubcatalogs.GetAt(p);		
			d->SetSelect(subcat);
		}
		ReadjustSubkatalog();
		if (subcat == subc_save) {
			break;
		}

	}
	
	UpdateAllViews(NULL);
	SetModifiedFlag(TRUE);	
}

void CIstoolDoc::OnUpdateDateiSubkatAllImport(CCmdUI* pCmdUI) 
{
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	CSubCatalog* subcat = (CSubCatalog*) d->GetSubCatPtr();
	pCmdUI->Enable(subcat==NULL ? false : true);
}

void CIstoolDoc::SetTitle(LPCTSTR s) {
	CString t = s;

#ifdef _DEBUG
	CString debugstr = "";
	char buf[256];
	GetModuleFileName(NULL,buf,255);

	int l = strlen(buf);
    for (int s1 = l-1; s1 > 0;  --s1) {
		if (buf[s1] == '\\') {
			buf[s1] = NULL;
			break;
		}
    }
    CString progdir = (CString) buf;
	CFileFind ff;
	CTime time = 0;
	ff.FindFile(progdir + "\\*.*");
	while (ff.FindNextFile()) {
		if (ff.GetFileName() == "spilot.exe") {
			ff.GetLastWriteTime(time);
			break;
		}
	}
	CString str1;
	if (time != 0) 
		str1.Format("%02d.%02d.%4d | %02d:%02d:%02d", time.GetDay(), time.GetMonth(), time.GetYear(), time.GetHour(), time.GetMinute(), time.GetSecond());
	else 
		str1 = "";
	debugstr.Format(" *** Debug (V: %s, S: %d, D: %s) ***", VERSION , SCHEMA, str1);
	t += debugstr;
#endif

	CDocument::SetTitle(t);
}


// __tab__ -Funktion für Shop
#include "tabdlg.h"
void CIstoolDoc::OnTabs()
{
	
	CTabDlg dlg(&m_shop, this);
	if (!(IDOK==dlg.DoModal())) {
	//Aktualisieren
		OnCommonWebsite(TRUE);
		SetModifiedFlag(TRUE);
	}
	return;

}

void CIstoolDoc::OnUpdateTabs(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnProjBddAuftrag()
{
	CBddOrderDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;
}

void CIstoolDoc::OnUpdateProjBddAuftrag(CCmdUI *pCmdUI)
{
	// TODO: Fügen Sie hier Ihren Befehlsaktualisierungs-UI-Behandlungscode ein.
}