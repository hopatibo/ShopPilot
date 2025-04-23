// ItemPage1.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "resource.h"
#include "EinstAnwend.h"
#include "Util.h"
#include <stdio.h>
#include <process.h>
#include "shop.h"
#include "pilotini.h"
#include ".\einstanwend.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CEinstAnwend, CPropertyPage)
IMPLEMENT_DYNCREATE(CEinstSonst, CPropertyPage)
IMPLEMENT_DYNCREATE(CEinstAliases, CPropertyPage)
IMPLEMENT_DYNCREATE(CEinstGutschein, CPropertyPage)


/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CEinstAnwend
CEinstAnwend::CEinstAnwend() : CPropertyPage(CEinstAnwend::IDD)
{
	//{{AFX_DATA_INIT(CEinstAnwend)
	m_vedit = FALSE;
	//}}AFX_DATA_INIT
}

CEinstAnwend::~CEinstAnwend()
{
}



void CEinstAnwend::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEinstAnwend)
	DDX_Text(pDX, IDC_EDIT_GIF, m_edit_gif);
	DDX_Text(pDX, IDC_EDIT_HTML, m_edit_html);
	DDX_Text(pDX, IDC_EDIT_TEXT, m_edit_text);
	DDX_Check(pDX, IDC_VEDIT, m_vedit);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEinstAnwend, CPropertyPage)
	//{{AFX_MSG_MAP(CEinstAnwend)
	ON_BN_CLICKED(IDC_B_EDIT_GIF, OnBEditGif)
	ON_BN_CLICKED(IDC_B_EDIT_HTML, OnBEditHtml)
	ON_BN_CLICKED(IDC_B_EDIT_TEXT, OnBEditText)
	ON_BN_CLICKED(IDC_VEDIT, OnVedit)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CEinstAnwend::OnBEditGif() 
{
	UpdateData();
	char *filter ="*.exe|*.exe;||";
	CFileDialog fd(TRUE,NULL,"C:\\*.exe",OFN_FILEMUSTEXIST,filter);
	if (fd.DoModal() == IDOK)
		m_edit_gif=fd.GetPathName();
	UpdateData(FALSE);
}

void CEinstAnwend::OnBEditHtml() 
{
	UpdateData();
	char *filter ="*.exe|*.exe;||";
	CFileDialog fd(TRUE,NULL,"C:\\*.exe",OFN_FILEMUSTEXIST,filter);
	if (fd.DoModal() == IDOK)
		m_edit_html=fd.GetPathName();
	UpdateData(FALSE);
}

void CEinstAnwend::OnBEditText() 
{
	UpdateData();
	char *filter ="*.exe|*.exe;||";
	CFileDialog fd(TRUE,NULL,"C:\\*.exe",OFN_FILEMUSTEXIST,filter);
	if (fd.DoModal() == IDOK)
		m_edit_text=fd.GetPathName();
	UpdateData(FALSE);
}


BOOL CEinstAnwend::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	if (m_vedit) {
		GetDlgItem(IDC_EDIT_HTML)->EnableWindow(false);
		GetDlgItem(IDC_B_EDIT_HTML)->EnableWindow(false);
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CEinstAnwend::OnVedit() 
{
	UpdateData();
	if (m_vedit) {
		GetDlgItem(IDC_EDIT_HTML)->EnableWindow(false);
		GetDlgItem(IDC_B_EDIT_HTML)->EnableWindow(false);
	}
	else {
		GetDlgItem(IDC_EDIT_HTML)->EnableWindow(true);
		GetDlgItem(IDC_B_EDIT_HTML)->EnableWindow(true);
	}
}


BOOL CEinstAnwend::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}


void CEinstAnwend::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();
}

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CEinstSonst
CEinstSonst::CEinstSonst() : CPropertyPage(CEinstSonst::IDD)
, m_ipstart(0)
, m_ipend(0)
{
	//{{AFX_DATA_INIT(CEinstSonst)
	m_endungpl = FALSE;
	m_noliveview = FALSE;
	//}}AFX_DATA_INIT
}

CEinstSonst::~CEinstSonst()
{
}

void CEinstSonst::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEinstSonst)
	DDX_Check(pDX, IDC_ENDUNGPL, m_endungpl);
	DDX_Check(pDX, IDC_NOLIVEVIEW, m_noliveview);
	//}}AFX_DATA_MAP
	DDX_IPAddress(pDX, IDC_IPADDRESS1, m_ipstart);
	DDX_IPAddress(pDX, IDC_IPADDRESS2, m_ipend);
}


BEGIN_MESSAGE_MAP(CEinstSonst, CPropertyPage)
	//{{AFX_MSG_MAP(CEinstSonst)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CEinstSonst::OnKillActive() 
{
	UpdateData();
	return CPropertyPage::OnKillActive();
}


void CEinstSonst::OnOk() 
{
	if (::IsWindow(m_hWnd)) UpdateData();
}


BOOL CEinstSonst::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}



/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CEinstAliases
CEinstAliases::CEinstAliases() : CPropertyPage(CEinstAliases::IDD)
{
}

CEinstAliases::~CEinstAliases()
{
}

void CEinstAliases::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEinstAliases)
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_ALIASLIST, m_aliaslist);
}


BEGIN_MESSAGE_MAP(CEinstAliases, CPropertyPage)
	//{{AFX_MSG_MAP(CEinstAliases)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CEinstAliases::OnKillActive() 
{
	SaveData();
	return CPropertyPage::OnKillActive();
}

void CEinstAliases::SaveData() {
	UpdateData();
	void* dummy;
	void* param;
	CString strdummy;

	OPERATION_TYPE dummy_ot;
	m_aliaslist.GetData(0,dummy_ot, strdummy,produktbeschreibung,dummy,param);
	m_aliaslist.GetData(1,dummy_ot, strdummy,ergaenzung1,dummy,param);
	m_aliaslist.GetData(2,dummy_ot, strdummy,ergaenzung2,dummy,param);
	m_aliaslist.GetData(3,dummy_ot, strdummy,ergaenzung3,dummy,param);
	m_aliaslist.GetData(4,dummy_ot, strdummy,ergaenzung4,dummy,param);
	m_aliaslist.GetData(5,dummy_ot, strdummy,zusatztext,dummy,param);
	m_aliaslist.GetData(6,dummy_ot, strdummy,listbox1,dummy,param);
	m_aliaslist.GetData(7,dummy_ot, strdummy,listbox2,dummy,param);

	Cpilotini::WriteProjectProfileString("aliases",DN_BESCHR,produktbeschreibung);
	Cpilotini::WriteProjectProfileString("aliases",DN_ERGAENZ1,ergaenzung1);
	Cpilotini::WriteProjectProfileString("aliases",DN_ERGAENZ2,ergaenzung2);
	Cpilotini::WriteProjectProfileString("aliases",DN_ERGAENZ3,ergaenzung3);
	Cpilotini::WriteProjectProfileString("aliases",DN_ERGAENZ4,ergaenzung4);
	Cpilotini::WriteProjectProfileString("aliases",DN_ZUSATZT,zusatztext);
	Cpilotini::WriteProjectProfileString("aliases",DN_LISTE1,listbox1); 
	Cpilotini::WriteProjectProfileString("aliases",DN_LISTE2,listbox2);
}

void CEinstAliases::OnOk() 
{
	if (::IsWindow(m_hWnd)) SaveData();
}


BOOL CEinstAliases::OnInitDialog()
{

	CPropertyPage::OnInitDialog();

	m_aliaslist.Initial("Standard",76,"Alias",190);

	produktbeschreibung = Cpilotini::GetProjectProfileString("aliases",DN_BESCHR);
	ergaenzung1 = Cpilotini::GetProjectProfileString("aliases",DN_ERGAENZ1);
	ergaenzung2 = Cpilotini::GetProjectProfileString("aliases",DN_ERGAENZ2);
	ergaenzung3 = Cpilotini::GetProjectProfileString("aliases",DN_ERGAENZ3);
	ergaenzung4 = Cpilotini::GetProjectProfileString("aliases",DN_ERGAENZ4);
	zusatztext = Cpilotini::GetProjectProfileString("aliases",DN_ZUSATZT);
	listbox1 = Cpilotini::GetProjectProfileString("aliases",DN_LISTE1); 
	listbox2 = Cpilotini::GetProjectProfileString("aliases",DN_LISTE2);

	m_aliaslist.AddItem(DN_BESCHR,produktbeschreibung,FPSPROPERTYITEMTYPE_TEXT,NULL, (void*) produktbeschreibung.GetBuffer(128));
	m_aliaslist.AddItem(DN_ERGAENZ1,ergaenzung1,FPSPROPERTYITEMTYPE_TEXT,NULL, (void*)  ergaenzung1.GetBuffer(128));
	m_aliaslist.AddItem(DN_ERGAENZ2,ergaenzung2,FPSPROPERTYITEMTYPE_TEXT,NULL, (void*)  ergaenzung2.GetBuffer(128));
	m_aliaslist.AddItem(DN_ERGAENZ3,ergaenzung3,FPSPROPERTYITEMTYPE_TEXT,NULL, (void*)  ergaenzung3.GetBuffer(128));
	m_aliaslist.AddItem(DN_ERGAENZ4,ergaenzung4,FPSPROPERTYITEMTYPE_TEXT,NULL, (void*)  ergaenzung4.GetBuffer(128));
	m_aliaslist.AddItem(DN_ZUSATZT,zusatztext,FPSPROPERTYITEMTYPE_TEXT,NULL, (void*)  zusatztext.GetBuffer(128));
	m_aliaslist.AddItem(DN_LISTE1,listbox1,FPSPROPERTYITEMTYPE_TEXT,NULL, (void*)  listbox1.GetBuffer(128));
	m_aliaslist.AddItem(DN_LISTE2,listbox2,FPSPROPERTYITEMTYPE_TEXT,NULL, (void*)  listbox2.GetBuffer(128));

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}


/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CEinstGutschein
CEinstGutschein::CEinstGutschein() : CPropertyPage(CEinstGutschein::IDD)
, m_gutschein_prefix(_T(""))
, m_gutschein_minwert(COleCurrency(0, 0))
{
}

CEinstGutschein::~CEinstGutschein()
{
}

void CEinstGutschein::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEinstGutschein)
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_GUTSCHEIN_PREFIX, m_gutschein_prefix);
	DDX_Text(pDX, IDC_GUTSCHEIN_MINWERT, m_gutschein_minwert);
}


BEGIN_MESSAGE_MAP(CEinstGutschein, CPropertyPage)
	//{{AFX_MSG_MAP(CEinstGutschein)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CEinstGutschein::OnKillActive() 
{
	SaveData();
	return CPropertyPage::OnKillActive();
}

void CEinstGutschein::SaveData() {
	UpdateData();
}

void CEinstGutschein::OnOk() 
{
	if (::IsWindow(m_hWnd)) SaveData();
}


BOOL CEinstGutschein::OnInitDialog()
{

	CPropertyPage::OnInitDialog();

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}


