// OptionPage1.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "resource.h"
#include "OptionPage1.h"
#include "Util.h"
#include "FileDialogs.h"
#include "CatAttrib.h"
#include "catobj.h"
#include "shop.h"
#include "DirDialog.h"
#include <stdio.h>
#include <process.h>

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(COptionPage1, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COptionPage1
COptionPage1::COptionPage1() : CPropertyPage(COptionPage1::IDD)
, m_lb_fetext(FALSE)
, m_nItemsperpageDefault(0)
, m_strItemsperpageSelectable(_T(""))
{
	//{{AFX_DATA_INIT(COptionPage1)
	m_lb_default_check = FALSE;
	m_catcss	= FALSE;
	//}}AFX_DATA_INIT
}

COptionPage1::~COptionPage1()
{
}

BOOL COptionPage1::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}

void COptionPage1::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();
}

void COptionPage1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionPage1)
	DDX_Check(pDX, IDC_LB_DEFAULT, m_lb_default_check);
	DDX_Check(pDX, IDC_CATCSS, m_catcss);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_LB_FETEXT, m_lb_fetext);
	DDX_Text(pDX, IDC_EDIT_ITEMSPERPAGE_DEFAULT, m_nItemsperpageDefault);
	DDX_Text(pDX, IDC_ITEMSPERPAGE_SELECTABLE, m_strItemsperpageSelectable);
}


BEGIN_MESSAGE_MAP(COptionPage1, CPropertyPage)
	//{{AFX_MSG_MAP(COptionPage1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



IMPLEMENT_DYNCREATE(COptionPage2, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COptionPage2
COptionPage2::COptionPage2() : CPropertyPage(COptionPage2::IDD)
{
	//{{AFX_DATA_INIT(COptionPage2)
	m_auto_hide_check = FALSE;
	//}}AFX_DATA_INIT
}

COptionPage2::~COptionPage2()
{
}

BOOL COptionPage2::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}


void COptionPage2::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();
}

void COptionPage2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionPage2)
	DDX_Check(pDX, IDC_AUTO_HIDE, m_auto_hide_check);
	DDX_Check(pDX, IDC_AUTO_ACTIVE, m_auto_active);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COptionPage2, CPropertyPage)
	//{{AFX_MSG_MAP(COptionPage2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COptionPage3

#include "istooldoc.h"
IMPLEMENT_DYNCREATE(COptionPage3, CPropertyPage)


 COptionPage3::COptionPage3() : CPropertyPage(COptionPage3::IDD)
{
	//{{AFX_DATA_INIT(COptionPage3)
	m_lv_haendler = _T("");
	m_lv_index_datei = FALSE;
	m_lv_logoff = FALSE;
	m_starturl = _T("");
	//}}AFX_DATA_INIT
}


void COptionPage3::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionPage3)
	DDX_CBString(pDX, IDC_LV_HAENDLER, m_lv_haendler);
	DDX_Check(pDX, IDC_LV_INDEX_DATEI, m_lv_index_datei);
	DDX_Check(pDX, IDC_LV_LOGOFF, m_lv_logoff);
	DDX_Text(pDX, IDC_STARTURL, m_starturl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COptionPage3, CDialog)
	//{{AFX_MSG_MAP(COptionPage3)
	ON_BN_CLICKED(IDC_LV_INDEX_DATEI, OnLvIndexDatei)
	ON_BN_CLICKED(IDC_LV_LOGOFF, OnLvIndexDatei)
	ON_CBN_SELCHANGE(IDC_LV_HAENDLER,OnLvIndexDatei) 
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COptionPage3 

BOOL COptionPage3::OnInitDialog() 
{
	CDialog::OnInitDialog();

	if (m_lv_index_datei) {
		GetDlgItem(IDC_LV_HAENDLER)->EnableWindow(FALSE);
		GetDlgItem(IDC_LV_LOGOFF)->EnableWindow(FALSE);
	} else {
		GetDlgItem(IDC_LV_HAENDLER)->EnableWindow(TRUE);
		GetDlgItem(IDC_LV_LOGOFF)->EnableWindow(TRUE);
	} 	


	{
		CComboBox *pcombo = (CComboBox*) GetDlgItem(IDC_LV_HAENDLER);

		POSITION p = m_pdoc->myhaendlerlist.GetHeadPosition();
		int indexsel = pcombo->InsertString(0,"<Standard>");
		pcombo->SetItemDataPtr(indexsel,(void*) -1);
		int i = 1;
		while (p) { 
			CHaendlerData *scat = m_pdoc->myhaendlerlist.GetAt(p);
			int index = pcombo->InsertString(i,scat->Gethid() + " " + scat->Gethname());
			if (atoi(scat->Gethid()) == atoi(m_lv_haendler)) indexsel = index; 
			pcombo->SetItemDataPtr(index,(void*) atoi(scat->Gethid()));
			m_pdoc->myhaendlerlist.GetNext(p);
			++i;
		}
		pcombo->SetCurSel(indexsel);
		m_starturl = m_pdoc->m_shop.GetStartupString(m_lv_index_datei,m_lv_logoff,atoi(m_lv_haendler));
	}


	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void COptionPage3::OnOk() 
{
	if (::IsWindow(m_hWnd)) {
		UpdateData();
		CComboBox *pcombo = (CComboBox*) GetDlgItem(IDC_LV_HAENDLER);
		int index = pcombo->GetCurSel();
		m_lv_haendler.Format("%d",pcombo->GetItemDataPtr(index));
	}
	m_pdoc->m_shop.lv_index_datei = m_lv_index_datei;
	m_pdoc->m_shop.lv_logoff      = m_lv_logoff;
	m_pdoc->m_shop.lv_haendler	  = m_lv_haendler;	
}


BOOL COptionPage3::OnKillActive() 
{

	UpdateData();
	CComboBox *pcombo = (CComboBox*) GetDlgItem(IDC_LV_HAENDLER);
	int index = pcombo->GetCurSel();
	m_lv_haendler.Format("%d",pcombo->GetItemDataPtr(index));
	
	return CPropertyPage::OnKillActive();
}


void COptionPage3::OnLvIndexDatei() 
{
	UpdateData();
	if (m_lv_index_datei) {
		GetDlgItem(IDC_LV_HAENDLER)->EnableWindow(FALSE);
		GetDlgItem(IDC_LV_LOGOFF)->EnableWindow(FALSE);
	} else {
		GetDlgItem(IDC_LV_HAENDLER)->EnableWindow(TRUE);
		GetDlgItem(IDC_LV_LOGOFF)->EnableWindow(TRUE);
	}

	CComboBox *pcombo = (CComboBox*) GetDlgItem(IDC_LV_HAENDLER);
	int index = pcombo->GetCurSel();
	m_lv_haendler.Format("%d",pcombo->GetItemDataPtr(index));
	m_starturl = m_pdoc->m_shop.GetStartupString(m_lv_index_datei,m_lv_logoff,atoi(m_lv_haendler));
	UpdateData(FALSE);
}



IMPLEMENT_DYNCREATE(COptionPage4, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COptionPage4
COptionPage4::COptionPage4() : CPropertyPage(COptionPage4::IDD)
, m_exp_xmltoansi(FALSE)
{
	//{{AFX_DATA_INIT(COptionPage4)
	m_auto_download = FALSE;
	//}}AFX_DATA_INIT
}

COptionPage4::~COptionPage4()
{
}

BOOL COptionPage4::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}


void COptionPage4::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();
}

void COptionPage4::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionPage4)
	DDX_Check(pDX, IDC_AUTO_DOWNLOAD, m_auto_download);
	DDX_Text(pDX, IDC_AUTO_DOWNLOAD_LINES, m_auto_download_lines);
	DDV_MinMaxInt(pDX, m_auto_download_lines, 1, 250000);
	DDX_Check(pDX, IDC_EXP_XML, m_exp_xml);
	DDX_Text(pDX, IDC_EXP_XML_DIR, m_exp_xml_dir);
	DDX_Check(pDX, IDC_EXP_CSV, m_exp_csv);
	DDX_Text(pDX, IDC_EXP_CSV_FILE, m_exp_csv_file);
	DDX_Check(pDX, IDC_EXP_NEWONLY, m_exp_newonly);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_EXP_XMLTOANSI, m_exp_xmltoansi);
}


BEGIN_MESSAGE_MAP(COptionPage4, CPropertyPage)
	//{{AFX_MSG_MAP(COptionPage4)
	ON_BN_CLICKED(IDC_XML_EXP_DIR_AUSW, OnXmlExpDirAusw)
	ON_BN_CLICKED(IDC_CSV_FILE_AUSW, OnCsvFileAusw)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


void COptionPage4::OnXmlExpDirAusw() 
{
	CDirDialog dirdia("Exportverzeichnis auswählen", TRUE);
	UpdateData();
	dirdia.m_strTitle = "Exportverzeichnis auswählen";
	if (dirdia.DoBrowse() == 1) {
		m_exp_xml_dir =  dirdia.m_strPath;
		UpdateData(FALSE);
	}   	
}

void COptionPage4::OnCsvFileAusw() 
{
	char *filter ="CSV Exportdatei (*.txt,*.csv)|*.txt;*.csv|Alle Dateien (*.*)|*.*||";
	UpdateData();
	CFileDialog fd(TRUE,NULL,NULL, OFN_FILEMUSTEXIST ,filter); 
	fd.m_ofn.lpstrTitle = "Exportdatei auswählen";
	fd.m_ofn.lpstrInitialDir = "C:\\";
	fd.m_ofn.lpstrFile = m_exp_csv_file.GetBuffer(_MAX_PATH);
	if (fd.DoModal() == IDOK) {
		m_exp_csv_file=fd.GetPathName();
		UpdateData(FALSE);
	}
}


IMPLEMENT_DYNCREATE(COptionPage5, CPropertyPage)
/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COptionPage5


#include "od_catsets.h"
#include "od_Bulkset.h"
#include "statobj.h"
#include ".\optionpage1.h"


COptionPage5::COptionPage5() : CPropertyPage(COptionPage5::IDD)
, m_ignorebrowser(_T(""))
, m_ignorehosts(_T(""))
{
	//{{AFX_DATA_INIT(COptionPage5)
	m_ConnectStr = _T("");
	//}}AFX_DATA_INIT
}

COptionPage5::~COptionPage5()
{
}



void COptionPage5::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionPage5)
	DDX_Text(pDX, IDC_ConnectStr, m_ConnectStr);
	DDX_Check(pDX, IDC_USEDATABASE, m_usedatabase);
	DDX_Text(pDX, IDC_MAXENTRIES, m_maxentries);
	DDV_MinMaxInt(pDX,m_maxentries,0,1000000);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_IGNOREBROWSERS, m_ignorebrowser);
	DDX_Text(pDX, IDC_IGNOREHOSTS, m_ignorehosts);
}


BEGIN_MESSAGE_MAP(COptionPage5, CPropertyPage)
	//{{AFX_MSG_MAP(COptionPage5)
	ON_BN_CLICKED(IDC_SELECT, OnSelect)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL COptionPage5::OnInitDialog() 
{
	CDialog::OnInitDialog();


	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void COptionPage5::OnSelect() {
	OpenDB();
}

BOOL COptionPage5::OpenDB() {

	CString prefix = CUtil::GetTablePrefix(m_pdoc);

	// no database name or can't connect to database
	m_Database.Open(NULL,FALSE,FALSE);
	if (!m_Database.IsOpen()) return false;
	
	m_ConnectStr = m_Database.GetConnectEx();

	if (ExistsTable(prefix + SHOPLOG)) { // Tabelle existiert schon
		if (IDYES == AfxMessageBox("Die Tabelle mit dem Namen " + SHOPLOG + " exitiert schon.\n\
 Wenn die Tabelle neu angelegt wird, werden die enthaltenen Daten gelöscht.\n\
 Möchten Sie das diese Tabelle neu angelegt wird ?",MB_YESNO)) {
	 
     		m_Database.ExecuteSQL("DROP TABLE "+ prefix + SHOPLOG);
		}
		else goto after_create_table; // keine Tabelle anlegen
	}
// Tabelle anlegen
m_Database.ExecuteSQL("CREATE TABLE " + prefix + SHOPLOG + " (\
	REQUEST CHAR(25),\
	SESSIONID CHAR(25),\
	PRODUCTID CHAR(25),\
	CLIENT VARCHAR(255),\
	BROWSER VARCHAR(255),\
	TYPE CHAR(25),\
	RTIME INT,\
	ATIME CHAR(25),\
	HAENDLERID CHAR(25),\
	KUNDENNR CHAR(40),\
	WKPRODSUM CHAR(25),\
	ADSOURCE CHAR(25))");

	m_Database.ExecuteSQL("CREATE UNIQUE INDEX SHOPLOGIDX ON " + prefix + SHOPLOG + "(SESSIONID,RTIME)");


after_create_table:

	if (IDYES == AfxMessageBox("Alle neuen Logeinträge werden jetzt in die angelegte Datenbanktabelle geschrieben.\n\
Möchten Sie, dass die schon im Speicher vorhandenen Logdaten vorab in die Tabelle\n\
eingefügt werden (dieser Vorgang kann je nach Umfang einige Minuten daueren) ?",MB_YESNO)) {

		CStatItemList *si = &(m_pdoc->mystats.GetHead())->mysitems;
		CWaitCursor wc;
		si->CopyItemsToDB(&m_Database);
		
	}
	m_Database.Close();
	UpdateData(false);
	return TRUE;
}


//Testen on Tabelle schon existiert
BOOL COptionPage5::ExistsTable(CString name)
{
	CTables *m_pTableset = new CTables(&m_Database);

	char lpszType[64];

	strcpy_s(lpszType, "'TABLE','VIEW'");
	if (!m_pTableset->Open(NULL,NULL,NULL,lpszType,CRecordset::snapshot))
		return FALSE;

	m_pTableset->MoveFirst();
	while (!m_pTableset->IsEOF())
	{
		if (m_pTableset->m_strTableName == name)
			return TRUE; // Ja gefunden
		m_pTableset->MoveNext();
	}
	return FALSE;
}

BOOL COptionPage5::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}

void COptionPage5::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();
	(m_pdoc->mystats.GetHead())->mysitems.ConnectStr = m_ConnectStr;
	(m_pdoc->mystats.GetHead())->mysitems.maxentries = m_maxentries;
	(m_pdoc->mystats.GetHead())->mysitems.usedatabase = (BOOL) m_usedatabase;
	(m_pdoc->mystats.GetHead())->mysitems.ignorehosts = m_ignorehosts ;
	(m_pdoc->mystats.GetHead())->mysitems.ignorebrowser = m_ignorebrowser ;
}




/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COptionPage6
// Einstellung default Templates

IMPLEMENT_DYNCREATE(COptionPage6, CPropertyPage)


COptionPage6::COptionPage6() : CPropertyPage(COptionPage6::IDD)
, m_detail(_T(""))
, m_artikel(_T(""))
, m_verz(_T(""))
{
}

COptionPage6::~COptionPage6()
{
}

BOOL COptionPage6::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}

void COptionPage6::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();

	m_pdoc->m_shop.def_templ_detail = m_detail;
	CItem::def_templ_detail = m_detail;
	m_pdoc->m_shop.def_templ_verz = m_verz;
	CPage::def_temp_produ = m_verz;
	m_pdoc->m_shop.def_templ_produ = m_artikel;
	CPage::def_temp_produ =m_artikel;

}

void COptionPage6::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionPage6)
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_EDIT_DETAIL, m_detail);
	DDX_Text(pDX, IDC_EDIT_ARTIKEL, m_artikel);
	DDX_Text(pDX, IDC_EDIT_VERZ, m_verz);
}


BEGIN_MESSAGE_MAP(COptionPage6, CPropertyPage)
	//{{AFX_MSG_MAP(COptionPage6)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnBnClickedEditvorlage)
	ON_BN_CLICKED(IDC_VORL_AUSW2, OnBnClickedVorlAusw2)
	ON_BN_CLICKED(IDC_EDITVORLAGE2, OnBnClickedEditvorlage2)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnBnClickedVorlAusw)
	ON_BN_CLICKED(IDC_EDITVORLAGE3, OnBnClickedEditvorlage3)
	ON_BN_CLICKED(IDC_VORL_AUSW3, OnBnClickedVorlAusw3)
END_MESSAGE_MAP()



void COptionPage6::OnBnClickedEditvorlage()
{
	UpdateData(true);
	CUtil::EditFile(m_pdoc->m_shop.m_Catalog + "\\" + m_verz);
}

void COptionPage6::OnBnClickedVorlAusw()
{
	UpdateData(true);
	CFileDialogs fd;
	fd.DoDlgHTML(m_pdoc->m_shop.m_Catalog,&m_verz);
	UpdateData(FALSE);
}


void COptionPage6::OnBnClickedEditvorlage2()
{
	UpdateData(true);
	CUtil::EditFile(m_pdoc->m_shop.m_Catalog + "\\" + m_artikel);
}

void COptionPage6::OnBnClickedVorlAusw2()
{
	UpdateData(true);
	CFileDialogs fd;
	fd.DoDlgHTML(m_pdoc->m_shop.m_Catalog,&m_artikel);
	UpdateData(FALSE);
}


void COptionPage6::OnBnClickedEditvorlage3()
{
	UpdateData(true);
	CUtil::EditFile(m_pdoc->m_shop.m_Catalog + "\\" + m_detail);
}

void COptionPage6::OnBnClickedVorlAusw3()
{
	UpdateData(true);
	CFileDialogs fd;
	fd.DoDlgHTML(m_pdoc->m_shop.m_Catalog,&m_detail);
	UpdateData(FALSE);
}


IMPLEMENT_DYNCREATE(COptionPage7, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COptionPage7
COptionPage7::COptionPage7() : CPropertyPage(COptionPage7::IDD)
, m_inlinemessages(FALSE)
{
	//{{AFX_DATA_INIT(COptionPage7)

	//}}AFX_DATA_INIT
}

COptionPage7::~COptionPage7()
{
}

BOOL COptionPage7::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}

void COptionPage7::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();
	m_pdoc->m_shop.m_bInlineMessages = m_inlinemessages;
}

void COptionPage7::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionPage7)
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_INLINEMESSAGES, m_inlinemessages);
}


BEGIN_MESSAGE_MAP(COptionPage7, CPropertyPage)
	//{{AFX_MSG_MAP(COptionPage7)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COptionPage8
IMPLEMENT_DYNCREATE(COptionPage8, CPropertyPage)

COptionPage8::COptionPage8() : CPropertyPage(COptionPage8::IDD)
{
	//{{AFX_DATA_INIT(COptionPage8)
	m_logo = _T("");
	m_zusatz_in_mail = FALSE;
	m_index_keywords = FALSE;
	//}}AFX_DATA_INIT
}

COptionPage8::~COptionPage8()
{
}

BOOL COptionPage8::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}

void COptionPage8::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();
}

void COptionPage8::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionPage8)
	DDX_Text(pDX, IDC_LOGO, m_logo);
	DDX_Check(pDX, IDC_ZusatzInMail, m_zusatz_in_mail);
	DDX_Check(pDX, IDC_KEYWORDS, m_index_keywords);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COptionPage8, CPropertyPage)
	//{{AFX_MSG_MAP(COptionPage8)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COptionPage9
IMPLEMENT_DYNCREATE(COptionPage9, CPropertyPage)

COptionPage9::COptionPage9() : CPropertyPage(COptionPage9::IDD)
, m_docttypetext(_T(""))
{
	//{{AFX_DATA_INIT(COptionPage9)
	m_xhtml = "";
	//}}AFX_DATA_INIT
}


#define HTML4 "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01 Transitional//EN\" \"http://www.w3.org/TR/html4/loose.dtd\">"
#define XHTML1 "<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.0 Transitional//EN\" \"http://www.w3.org/TR/xhtml1/DTD/xhtml1-transitional.dtd\"> <html xmlns=\"http://www.w3.org/1999/xhtml\">"
#define HTML5 "<!DOCTYPE html>"

COptionPage9::~COptionPage9()
{
}

BOOL COptionPage9::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}

void COptionPage9::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();

	if (!this->m_hWnd) return; // Falls Seite noch nicht erzeugt wurde

	int index = m_htmlcombo.GetCurSel();
	if (index == 0) m_xhtml = "";
	if (index == 1) m_xhtml = " /";
	if (index == 2) m_xhtml = "";

}

void COptionPage9::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionPage9)
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_HTML, m_htmlcombo);
	DDX_Text(pDX, IDC_DOCTYPE, m_docttypetext);
}


BEGIN_MESSAGE_MAP(COptionPage9, CPropertyPage)
	//{{AFX_MSG_MAP(COptionPage9)
	//}}AFX_MSG_MAP
	ON_CBN_SELCHANGE(IDC_HTML, OnCbnSelchangeHtml)
END_MESSAGE_MAP()



BOOL COptionPage9::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	m_htmlcombo.InsertString(0,"HTML 4.01 transitional");
	m_htmlcombo.InsertString(1,"XHTML 1.0 transitional");
	m_htmlcombo.InsertString(2,"HTML 5");

	int index;
	if (m_xhtml == "")   index = 2;
	if (m_xhtml == " /") index = 1;

	m_htmlcombo.SetCurSel(index);

	if (index == 0) m_docttypetext = HTML4  ;
	if (index == 1) m_docttypetext = XHTML1 ;
	if (index == 2) m_docttypetext = HTML5 ;
	
	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}



void COptionPage9::OnCbnSelchangeHtml()
{
	int index;
	index = m_htmlcombo.GetCurSel();

	if (index == 0) m_docttypetext = HTML4  ;
	if (index == 1) m_docttypetext = XHTML1 ;
	if (index == 2) m_docttypetext = HTML5 ;
	
	UpdateData(false);
}





/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COptionPage10
IMPLEMENT_DYNCREATE(COptionPage10, CPropertyPage)

COptionPage10::COptionPage10() : CPropertyPage(COptionPage10::IDD)
{
	//{{AFX_DATA_INIT(COptionPage10)
	/*BOOL m_bMD5PWDOnline;
	BOOL m_bMD5PWDAll;*/
	//}}AFX_DATA_INIT
}

COptionPage10::~COptionPage10()
{
}

BOOL COptionPage10::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}

void COptionPage10::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();

	if (!this->m_hWnd) return; // Falls Seite noch nicht erzeugt wurde

	BOOL bOnline = ((CButton*)GetDlgItem(IDC_CHECK_MD5PWD_ONLINE))->GetCheck();
	BOOL bAll    = ((CButton*)GetDlgItem(IDC_CHECK_MD5PWD_ALL))->GetCheck();

	// WECHSEL der Online-Verschlüsselung
	if (bOnline && !pISTOOLDOC->m_shop.m_bMD5PWDOnline) {
		pISTOOLDOC->m_shop.m_bMD5PWDRewriteAllOnlinePasswords = TRUE;
		pISTOOLDOC->m_shop.m_bMD5PWDRewriteAllLiveviewPasswords = TRUE;
		pISTOOLDOC->m_shop.m_bMD5PWDOnline = TRUE;
		pISTOOLDOC->SetModifiedFlag();
	} else if (!bOnline && pISTOOLDOC->m_shop.m_bMD5PWDOnline) {
		pISTOOLDOC->m_shop.m_bMD5PWDRewriteAllOnlinePasswords = TRUE;
		pISTOOLDOC->m_shop.m_bMD5PWDRewriteAllLiveviewPasswords = TRUE;
		pISTOOLDOC->m_shop.m_bMD5PWDOnline = FALSE;
		pISTOOLDOC->SetModifiedFlag();
	}

	// Der Fall: Verschlüsselung im WC wurde weiter unten schon abgehandelt.
}

void COptionPage10::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionPage10)
	//}}AFX_DATA_MAP
	/*DDX_Control(pDX, IDC_HTML, m_htmlcombo);
	DDX_Text(pDX, IDC_DOCTYPE, m_docttypetext);*/
}


BEGIN_MESSAGE_MAP(COptionPage10, CPropertyPage)
	//{{AFX_MSG_MAP(COptionPage10)
	//}}AFX_MSG_MAP
	//ON_CBN_SELCHANGE(IDC_HTML, OnCbnSelchangeHtml)
	ON_BN_CLICKED(IDC_CHECK_MD5PWD_ALL, OnBnClickedCheckMd5pwdAll)
END_MESSAGE_MAP()



BOOL COptionPage10::OnInitDialog()
{
	CPropertyPage::OnInitDialog();



	/*m_htmlcombo.InsertString(0,"HTML 4.01 transitional");
	m_htmlcombo.InsertString(1,"XHTML 1.0 transitional");

	int index;
	if (m_xhtml == "")   index = 0;
	if (m_xhtml == " /") index = 1;

	m_htmlcombo.SetCurSel(index);

	if (index == 0) m_docttypetext = HTML4  ;
	if (index == 1) m_docttypetext = XHTML1 ;
	
	UpdateData(false);*/

	CButton* pBtnOnline = ((CButton*)GetDlgItem(IDC_CHECK_MD5PWD_ONLINE));
	CButton* pBtnAll = ((CButton*)GetDlgItem(IDC_CHECK_MD5PWD_ALL));

	if (pISTOOLDOC->m_shop.m_bMD5PWDWorkcenter) {
		// Falls diese Option gesetzt wurde, ist die Verschlüsselung überall aktiv und kann auch 
		// nicht mehr rückgängig gemacht werden!
		pBtnAll->SetCheck(1);
		pBtnAll->EnableWindow(FALSE);
		pBtnOnline->SetCheck(1);
		pBtnOnline->EnableWindow(FALSE);
	} else {
		pBtnAll->SetCheck(0);
		pBtnAll->EnableWindow(TRUE);
		pBtnOnline->SetCheck(pISTOOLDOC->m_shop.m_bMD5PWDOnline);
		pBtnOnline->EnableWindow(TRUE);
	}

	// Sonderfall: Datenreplizierung für Kunden abgeschaltet
	if (pISTOOLDOC->m_shop.dra_user) {
		pBtnAll->EnableWindow(FALSE);
		pBtnOnline->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_DRA_USER)->ShowWindow(SW_SHOW);
		return TRUE;
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}


void COptionPage10::OnBnClickedCheckMd5pwdAll()
{
	//IDC_CHECK_MD5PWD_ONLINE
	//IDC_CHECK_MD5PWD_ALL

	if (((CButton*)GetDlgItem(IDC_CHECK_MD5PWD_ALL))->GetCheck()) {
		if (IDYES == AfxMessageBox("Möchten Sie wirklich alle Benutzerpasswörter des Shops verschlüsseln?\n\
Die ursprünglichen Klartext-Passwörter können danach nicht wiederhergestellt werden!\n\
Die Passwörter werden direkt verschlüsselt, sobald Sie diesen Dialog mit 'Ja' bestätigen.", MB_YESNO)) {
			AfxMessageBox("na denn...");
			((CButton*)GetDlgItem(IDC_CHECK_MD5PWD_ONLINE))->SetCheck(1);
			((CButton*)GetDlgItem(IDC_CHECK_MD5PWD_ONLINE))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_MD5PWD_ALL))->EnableWindow(FALSE);

			// Direkt eintragen...
			// Kann eh nicht mehr rückgängig gemacht werden, 
			// ausser der Shop wird ohne speichern geschlossen.
			// Sonstige Einstellungen in OnOK eintragen.
			pISTOOLDOC->m_shop.m_bMD5PWDOnline = TRUE;
			pISTOOLDOC->m_shop.m_bMD5PWDWorkcenter = TRUE;
			pISTOOLDOC->m_shop.m_bMD5PWDRewriteAllOnlinePasswords = TRUE;
			pISTOOLDOC->m_shop.m_bMD5PWDRewriteAllLiveviewPasswords = TRUE;

			POSITION pos = pISTOOLDOC->myuserlist.GetHeadPosition();
			while (pos) {
				CUserData *pUser = pISTOOLDOC->myuserlist.GetAt(pos);
				pUser->SetPasswd(CUtil::EncryptUserPassword(pUser->GetPasswd()));
				pISTOOLDOC->myuserlist.GetNext(pos);
			}


			pISTOOLDOC->SetModifiedFlag();

		} else {
			((CButton*)GetDlgItem(IDC_CHECK_MD5PWD_ALL))->SetCheck(0);
		}
	}
}

IMPLEMENT_DYNCREATE(COptionPageBackups, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COptionPage1
COptionPageBackups::COptionPageBackups() : CPropertyPage(COptionPageBackups::IDD)
, m_strBackupDir(_T(""))
, m_nBackupCount(0)
{
	//{{AFX_DATA_INIT(COptionPageBackups)
	//}}AFX_DATA_INIT
}

COptionPageBackups::~COptionPageBackups()
{
}

BOOL COptionPageBackups::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}

void COptionPageBackups::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();
}

void COptionPageBackups::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionPageBackups)
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_EDIT_BACKUPDIR, m_strBackupDir);
	DDX_Text(pDX, IDC_EDIT_BACKUPCOUNT, m_nBackupCount);
}


BEGIN_MESSAGE_MAP(COptionPageBackups, CPropertyPage)
	//{{AFX_MSG_MAP(COptionPageBackups)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_SELECT_DIR, &COptionPageBackups::OnBnClickedBtnSelectDir)
	ON_BN_CLICKED(IDC_BTN_OPEN_BACKUPDIR, &COptionPageBackups::OnBnClickedBtnOpenBackupdir)
END_MESSAGE_MAP()

void COptionPageBackups::OnBnClickedBtnSelectDir()
{
	// Quellenverzeichnis auswählen
	UpdateData();
	CDirDialog dlg("Bitte wählen Sie das Backupverzeichnis", TRUE);
	//dlg.m_strInitDir = m_strBackupDir;
	if (int tmp = dlg.DoBrowse(m_strBackupDir)) {
		m_strBackupDir = dlg.m_strPath;
		UpdateData(0);
	}
}


void COptionPageBackups::OnBnClickedBtnOpenBackupdir()
{
	UpdateData();
	ShellExecute(0, 0, "explorer.exe", m_strBackupDir, 0, SW_SHOW);
}
