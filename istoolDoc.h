// istoolDoc.h : interface of the CIstoolDoc class
//
/////////////////////////////////////////////////////////////////////////////


#ifndef CISTOOLDOC_H_GELADEN
#define CISTOOLDOC_H_GELADEN

//#include "MyObList.h"

#include "Shop.h"	// Hinzugefügt von ClassView
#include "StatObj.h"
#include "TextObj.h"
#include "MultiMap.h"
#include "VisualForms/VFView.h"
#include "spadmin/Admin.h"
// Neu seit: HTMLEditor
#include "ViewTab.h"
// Ende neu
#include "VFLists.h"
#include "mylists.h"
#include "DBDef.h"

class CIstoolMView;
class CTabView; //neu
class CHTMLView;
// Neu seit: HTMLEditor
class CIstoolRightView;
class CIstoolKipListView;
class CIstoolKundenListView;
class CIstoolAuftrListView;
// Ende neu
class CKundenFilter;
class CFilesMView;
class CIstoolMVMerch;
class CMyCmdLineInfo;
class CIstoolRVKip;


class CIstoolDoc : public CDocument
{
protected: // create from serialization only
	CIstoolDoc();
	DECLARE_DYNCREATE(CIstoolDoc)

// Attributes
public:
	BOOL SubkatNeu(CSubCatalog* pSCat, CString strSubcatname = "", CString langname = "",
						   BOOL auto_active_newitem = FALSE, BOOL auto_active_newpage = FALSE, 
						   BOOL auto_hide_page = FALSE, BOOL hide_pages_and_items = FALSE );
	void ResetRightViews();
	void BuildDefOrderStateList();
	CAdmin admin;
	CStringList m_module;		// Liste der inst. Moduldateien (.mod), 
								// rel. zum Proj.-Pfad
	CFilesMView* m_pFilesMView;
	CIstoolMVMerch *m_pMVMerch;
	CIstoolMView *m_pMListView;
	CIstoolKipListView *m_pKipListView;
	CIstoolKundenListView* m_pKListView;
	CIstoolAuftrListView* m_pAListView;
	CIstoolRVKip* m_rvkip;

	CVFView* m_pDiagrammView;
	CVFTextList m_VisualFormsTexte;
	CVFSeiteList m_VisualFormsSeiten;
	CVFLineList m_VisualFormsLinien;
	CPageList mypages;
	CItemList myitems;
	CSubItemList mysubitems;
	CFrameList myframes;
	CAListList myalists;
	CExtFileObjList myextfiles;
	CStatObjList mystats;
	CAutoGenImageList myautogenimages;

//	CTextObjList texts;
	CUserDataList myuserlist;  // Benutzer mit Login
	CAddressDataList myaddresslist;  // Lieferadressen etc.
	CHaendlerDataList myhaendlerlist;  // Filialhändler
	CKipList mykiplist;  //Kundenindividuelle Preise

	CSubCatalogList mysubcatalogs;  // Sub-Kataloge

	CFormObjList myforms;  // Formulare

	CKundenFilterList mykfilter;  // Filter für Kunden

	static CMultiMap itemmap;
	
	CArray <BOOL,BOOL> subcat_opt_auto_hide_page;
	void UpdateSubcatOptions();

	enum ViewType {KatalogView = 0,StatView = 1};
	ViewType m_ActiveView;

	CAufschlagList myaufschlaglist; // Versand od. Zahlungsabh. Aufschläge
	CLieferzoneList myzonenlist; // Lieferland abhängige Aufschläge

	BOOL* walkObj(CPage *pp);
	CMultiMap *ppagemap;
	CMultiMap *pitemmap;
	void init_walkObj_pages();
	void init_walkObj_items();

	// Neu seit: HTMLEditor
	CIstoolRightView* m_pRightView;
	// Ende neu

	CUFileList myufiles;

	CDelAListList myDelAListList;

	
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CIstoolDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	virtual BOOL OnSaveDocument(LPCTSTR lpszPathName);
	virtual void DeleteContents();
	//}}AFX_VIRTUAL

// Implementation
public:
	void UpdateLinkData();
	CItem* FindSourceItem(CItem * i);
	BOOL myfilesaveas();
	void WriteCgi(CString logo_text,
				  CString navi_template ="", CString  order_template="",
				  CString cart_template ="", CString  merchack="", 
				  CString emailmerchant ="", CString custack="",
				  CString emailmerreply="",
				  CString csubject= "", CString msubject ="",
				  CString search_template="",CString notfound_template="",
				  CString showwk_template="",
				  CString search_text ="",
				  CString errmsg_templ ="",
				  CString okmsg_templ = "",
				  BOOL positionenzaehlen = false,
				  BOOL keinwarenkorb=false,
			      CString jsmvars = "",
				  BOOL liveview = FALSE,
				  BOOL zwk_letzte_seite = FALSE,
  				  BOOL reloadsperre_deaktiv = false,
				  BOOL cdshop = false);

	CString SEP;
	void WriteCatalog(CPage *p, CStdioFile *f, CStdioFile *df, int conv = 0);
	CString WriteDetail(CItem *it, CStdioFile* df); 
	void WriteLists(CStdioFile* f, CString *str, int conv = 0);
	void WriteSitem(CStdioFile* f, CString *str, int conv = 0);
	void WritePage(CPage *pp,  CString *str);
	void WriteItem(CItem *it,  CString *str);
	void WriteUser();
	void StartSBuilder();

//	CString Translate (CString l);
	void GetRessources(CString &res);
	void GetSubcatLang(CString &scatlang);

	void DelResetLokal();
	void DelReset();

	CShop m_shop;
	// für Projektinfo
	int Seiten;
	int Artikel;
	int Listen;
	int Dateien;

	CHTMLView* m_pHTMLView;

	void TempExportPage(CString &str,CString Id);
	void TempExportItem(CString &str,CString Id);
	BOOL OnCommonWebsite(BOOL liveview, BOOL NoReplication = FALSE, BOOL cdshop = FALSE);

	CItem* GetFirstPageItem(CString PageId);
	BOOL m_DocIsOpen;
	BOOL m_is_ep_basic;
	CTabView* m_pTabView; //neu
	void InitDataLinks();
	void GetPageId(CPage *pg);
	void OnProjDarst();
	PROCESS_INFORMATION *p_liveviewpi;

	BOOL AutoHandler(int mode/* = 0*/, CMyCmdLineInfo* pCmdLineInfo);
	BOOL auto_import;

	enum cdenabler_status {unknown = 0, disabled = 1,  enabled = 2};
	cdenabler_status cdenabler;

	void AddSubItemEx();
	BOOL isLinkToItem(CItem* x);

	CString GetLockFilename(CString PathName,CString &DocumentDir);
	void ReadjustSubkatalog();
	void SaveSheets();
	void InvalidateSheets();
	CSubCatalog* GetCurrentSubcat();
	CString GetSQLiteDBFile();


	virtual void SetTitle(LPCTSTR  s);

	virtual ~CIstoolDoc();

	void Katalog(int mode = 0);
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	CString m_pathname;

protected:
	BOOL bClosingApp;

// Generated message map functions
protected:
	//{{AFX_MSG(CIstoolDoc)
	afx_msg void OnVorlagenverz();
	afx_msg void OnFileNew();
	afx_msg void OnUpdateFileSave(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFileSaveAs(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditDelete(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFilePrint(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFilePrintPreview(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFilePrintSetup(CCmdUI* pCmdUI);
	afx_msg void OnUpdateImport(CCmdUI* pCmdUI);
	afx_msg void OnUpdateVorlagenverz(CCmdUI* pCmdUI);
	afx_msg void OnKurzbeschreibung();
	afx_msg void OnKatalog();
	afx_msg void OnWebsite();
	afx_msg void OnUpdateWebsite(CCmdUI* pCmdUI);
	afx_msg void OnUpdateKatalog(CCmdUI* pCmdUI);
	afx_msg void OnWebEinst();
	afx_msg void OnUpdateWebEinst(CCmdUI* pCmdUI);
	afx_msg void OnUpdateLokalabl(CCmdUI* pCmdUI);
	afx_msg void OnUpdateProjDarst(CCmdUI* pCmdUI);
	afx_msg void OnOption();
	afx_msg void OnUpdateOption(CCmdUI* pCmdUI);
	afx_msg void OnInterwebsite();
	afx_msg void OnUpdateInterwebsite(CCmdUI* pCmdUI);
	afx_msg void OnInsertfile();
	afx_msg void OnUpdateInsertfile(CCmdUI* pCmdUI);
	afx_msg void OnNewStat();
	afx_msg void OnUpdateNewStat(CCmdUI* pCmdUI);
	afx_msg void OnHFaq();
	afx_msg void OnHLizenzeingeben();
	afx_msg void OnHlizenzkeyAnfordern();
	afx_msg void OnUpdateHLizenzeingeben(CCmdUI* pCmdUI);
	afx_msg void OnDelStat();
	afx_msg void OnUpdateDelStat(CCmdUI* pCmdUI);
	afx_msg void OnDelOrder();
	afx_msg void OnUpdateDelOrder(CCmdUI* pCmdUI);
	afx_msg void OnWaehrung();
	afx_msg void OnUpdateWaehrung(CCmdUI* pCmdUI);
	afx_msg void OnEditlist();
	afx_msg void OnUpdateEditlist(CCmdUI* pCmdUI);
	afx_msg void OnFileImport();
	afx_msg void OnUpdateFileImport(CCmdUI* pCmdUI);
	afx_msg void OnProjeigen();
	afx_msg void OnUpdateProjeigen(CCmdUI* pCmdUI);
//	afx_msg void OnSprache();
//	afx_msg void OnUpdateSprache(CCmdUI* pCmdUI);
	afx_msg void OnShopdatenExportAuftrag();
	afx_msg void OnShopdatenExportStatistik();
	afx_msg void OnUpdateShopdatenExportAuftrag(CCmdUI* pCmdUI);
	afx_msg void OnUpdateShopdatenExportStatistik(CCmdUI* pCmdUI);
	afx_msg void OnDateiImportdatenbankImport();
	afx_msg void OnDateiImportdatenbankImport_User();
	afx_msg void OnDateiImportdatenbankImport_Address();
	afx_msg void OnDateiImportdatenbankImport_Kip();
	afx_msg void OnUpdateDateiImportdatenbankImport(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDateiImportdatenbankImport_User(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDateiImportdatenbankImport_Address(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDateiImportausdatenbankImport_Kip(CCmdUI* pCmdUI);
	afx_msg void OnDateiImportdatenbankNeuedatenquelle();
	afx_msg void OnUpdateDateiImportdatenbankNeuedatenquelle(CCmdUI* pCmdUI);
	afx_msg void OnDateiImportdatenbankNeuedatenquelle_User();
	afx_msg void OnUpdateDateiImportdatenbankNeuedatenquelle_User(CCmdUI* pCmdUI);
	afx_msg void OnBearbeitenEinstellung();
	afx_msg void OnUpdateBearbeitenEinstellung(CCmdUI* pCmdUI);
	afx_msg void OnProjektLogo();
	afx_msg void OnUpdateProjektLogo(CCmdUI* pCmdUI);
	afx_msg void OnDateiNeueslayout();
	afx_msg void OnUpdateDateiNeueslayout(CCmdUI* pCmdUI);
	afx_msg void OnIdErstellenLive();
	afx_msg void OnUpdateIdErstellenLive(CCmdUI* pCmdUI);
	afx_msg void OnShopdatenExportSuch();
	afx_msg void OnUpdateShopdatenExportSuch(CCmdUI* pCmdUI);
	afx_msg void OnDelSearch();
	afx_msg void OnUpdateDelSearch(CCmdUI* pCmdUI);
	afx_msg void OnUpdateStartBrowser(CCmdUI* pCmdUI);
	afx_msg void OnStartBrowser();
	afx_msg void OnErstellenDatenbank();
	afx_msg void OnUpdateErstellenDatenbank(CCmdUI* pCmdUI);
	afx_msg void OnErstellenDatenbankLokal();
	afx_msg void OnUpdateErstellenDatenbankLokal(CCmdUI* pCmdUI);
	afx_msg void OnDatenbankOptionen();
	afx_msg void OnUpdateDatenbankOptionen(CCmdUI* pCmdUI);
	afx_msg void OnDateiSubkatalogLoeschen();
	afx_msg void OnDateiSubkatNeu();
	afx_msg void OnDateiSubkatImport();
	afx_msg void OnUpdateDateiSubkatImport(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDateiSubkatLoeschen(CCmdUI* pCmdUI);
	afx_msg void OnProjBddArtikel();
	afx_msg void OnUpdateProjBddArtikel(CCmdUI* pCmdUI);
	afx_msg void OnProjBddSubcArtikel();
	afx_msg void OnUpdateProjBddSubcArtikel(CCmdUI* pCmdUI);
	afx_msg void OnProjBddUser();
	afx_msg void OnUpdateProjBddUser(CCmdUI* pCmdUI);
	afx_msg void OnProjBddAdr();
	afx_msg void OnUpdateProjBddAdr(CCmdUI* pCmdUI);
	afx_msg void OnProjBddMerch();
	afx_msg void OnUpdateProjBddMerch(CCmdUI* pCmdUI);
	afx_msg void OnFileSave();
	afx_msg void OnFileSaveAs();
	afx_msg void OnDateiSubkatalogUmbenenne();
	afx_msg void OnSelchangeSubkatalog();
	afx_msg void OnSBuilder();
	afx_msg void OnUpdateSBuilder(CCmdUI* pCmdUI);
	afx_msg void OnViewFormatToolbar();
	afx_msg void OnUpdateViewFormatToolbar(CCmdUI* pCmdUI);
	afx_msg void OnViewToolbar();
	afx_msg void OnUpdateViewToolbar(CCmdUI* pCmdUI);
	afx_msg void OnViewStatusBar();
	afx_msg void OnUpdateViewStatusBar(CCmdUI* pCmdUI);
	afx_msg void OnDateiSubkatAllImport();
	afx_msg void OnUpdateDateiSubkatAllImport(CCmdUI* pCmdUI);
	afx_msg void OnTabs();
	afx_msg void OnUpdateTabs(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnProjBddAuftrag();
	afx_msg void OnUpdateProjBddAuftrag(CCmdUI *pCmdUI);
	afx_msg void OnDateiImportdatenbankImport_Auftrag();
	afx_msg void OnUpdateDateiImportdatenbankImport_Auftrag(CCmdUI* pCmdUI);
	afx_msg void OnModulverwaltung();
	afx_msg void OnUpdateModulverwaltung(CCmdUI *pCmdUI);
	afx_msg void OnProfilLaden();
	afx_msg void OnProfilSpeichern();
	afx_msg void OnUpdateProfilSpeichern(CCmdUI *pCmdUI);
	afx_msg void OnUpdateProfilLaden(CCmdUI *pCmdUI);
	afx_msg void OnDateiImporttextdateiassistent();
	afx_msg void OnUpdateDateiImporttextdateiassistent(CCmdUI *pCmdUI);
	afx_msg void OnNewStatDebug();
	afx_msg void OnCbnSelchangeOnoffline();
	afx_msg void OnErsetllenCdshop();
	afx_msg void OnUpdateErsetllenCdshop(CCmdUI *pCmdUI);
	afx_msg void OnOdAlteAuftraegeLoeschen();
	afx_msg void OnUpdateOdAlteAuftraegeLoeschen(CCmdUI *pCmdUI);
	afx_msg void OnDevtools();
	afx_msg void OnProjBddAuftragpos();
	afx_msg void OnUpdateProjBddAuftragpos(CCmdUI *pCmdUI);
	afx_msg void OnHilfeStart();
	afx_msg void OnUpdateHilfeStart(CCmdUI* pCmdUI);
	afx_msg void OnProjectNotes();
	afx_msg void OnUpdateProjectNotes(CCmdUI* pCmdUI);
	virtual BOOL CanCloseFrame(CFrameWnd* pFrame);
	afx_msg void OnSubkatalogTemplatesFromDir();
	afx_msg void OnUpdateSubkatalogTemplatesFromDir(CCmdUI *pCmdUI);
	afx_msg void OnProjektBildverarbeitung();
	afx_msg void OnUpdateProjektBildverarbeitung(CCmdUI *pCmdUI);
	afx_msg void OnToolbarDropDown(NMHDR* header, LRESULT* plRes);
	afx_msg void OnAnsichtHtml();
	afx_msg void OnUpdateAnsichtHtml(CCmdUI *pCmdUI);
	afx_msg void OnImportausdatenbankImportmerch();
	afx_msg void OnUpdateImportausdatenbankImportmerch(CCmdUI *pCmdUI);
	afx_msg void OnSubkatalogId();
	afx_msg void OnUpdateSubkatalogId(CCmdUI *pCmdUI);
	afx_msg void OnUpdateAccErstellen(CCmdUI *pCmdUI);
	afx_msg void OnAccErstellen();
	afx_msg void OnUpdateAccDbanlegen(CCmdUI *pCmdUI);
	afx_msg void OnAccDbanlegen();
	afx_msg void OnShopLock();
	afx_msg void OnUpdateShopLock(CCmdUI *pCmdUI);
	afx_msg void OnLangzeitstatistikEinstellungen();
	afx_msg void OnUpdateLangzeitstatistikEinstellungen(CCmdUI *pCmdUI);
	afx_msg void OnBenutzerdefiniertedatenfelderOl2upgrade();
	afx_msg void OnUpdateBenutzerdefiniertedatenfelderOl2upgrade(CCmdUI *pCmdUI);
	afx_msg void OnProjBendefPage();
	afx_msg void OnProjektDesignanpassen();
	afx_msg void OnUpdateProjektDesignanpassen(CCmdUI *pCmdUI);
};
#endif
/////////////////////////////////////////////////////////////////////////////
