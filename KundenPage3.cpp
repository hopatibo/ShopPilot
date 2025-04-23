// KundenPage3.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "Util.h"
#include "subcatsetdlg.h"
#include "KundenPage3.h"
#include "KundenSheet.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CKundenPage3 (Login etc)

IMPLEMENT_DYNCREATE(CKundenPage3, CPropertyPage)

CKundenPage3::CKundenPage3() : CPropertyPageExt(CKundenPage3::IDD)
{
	//{{AFX_DATA_INIT(CKundenPage3)
	m_login = _T("");
	m_password = _T("");
	m_kundennr = _T("");
	//}}AFX_DATA_INIT
}

CKundenPage3::~CKundenPage3()
{
}

void CKundenPage3::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CKundenPage3)
	DDX_Control(pDX, IDC_HAENDLER, m_haendler);
	DDX_Control(pDX, IDC_CTYPE, ctypectrl);
	DDX_Control(pDX, IDC_SUBCAT, m_subcat);
	DDX_Login(pDX, IDC_LOGIN, m_login);
	DDX_Text(pDX, IDC_PASSWORD, m_password);
	DDX_UserID(pDX, IDC_KUNDENNR, m_kundennr);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CKundenPage3, CPropertyPage)
	//{{AFX_MSG_MAP(CKundenPage3)
	ON_EN_CHANGE(IDC_HAENDLER, OnChange)
	ON_EN_CHANGE(IDC_CTYPE, OnChange)
	ON_EN_CHANGE(IDC_SUBCAT, OnChange)
	ON_EN_CHANGE(IDC_LOGIN, OnChange)
	ON_EN_CHANGE(IDC_PASSWORD, OnChange)
	ON_EN_CHANGE(IDC_KUNDENNR, OnChange)
	ON_CBN_CLOSEUP(IDC_SUBCAT, OnCloseSubcatCombo)
	ON_CBN_CLOSEUP(IDC_HAENDLER, OnChange)
	ON_CBN_CLOSEUP(IDC_CTYPE, OnChange)
	ON_CBN_EDITUPDATE(IDC_SUBCAT, OnChange)
	ON_CBN_EDITUPDATE(IDC_HAENDLER, OnChange)
	ON_CBN_EDITUPDATE(IDC_CTYPE, OnChange)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BTN_SETNEWPWD, OnBnClickedBtnSetnewpwd)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CKundenPage3 
// 
void CKundenPage3::SetData() 
{
	{
		m_subcat.ResetContent();
		Updatelistbox();
	}
	{
		m_haendler.ResetContent();
		POSITION p = m_pdoc->myhaendlerlist.GetHeadPosition();
		int indexsel = m_haendler.InsertString(0,"<Standard>");
		m_haendler.SetItemDataPtr(indexsel,(void*) -1);
		int i = 1;
		while (p) { 
			CHaendlerData *scat = m_pdoc->myhaendlerlist.GetAt(p);
			int index = m_haendler.InsertString(i,scat->Gethname());
			if (atoi(scat->Gethid()) == m_haendlerid) indexsel = index; 
			m_haendler.SetItemDataPtr(index,(void*) atoi(scat->Gethid()));
			m_pdoc->myhaendlerlist.GetNext(p);
			++i;
		}
		m_haendler.SetCurSel(indexsel);
	}
	{	// Setzen IMMER
		ctypectrl.ResetContent();
		ctypectrl.InsertString(0,"Eintrag");
		ctypectrl.InsertString(1,"Online");
		ctypectrl.InsertString(2,"Admin");
		ctypectrl.InsertString(3,"Vertreter");
		ctypectrl.SetCurSel(m_ctype);

		// Aber auswählbar nur, wenn Forms registriert
		if (!CUtil::LicenseGetOptionb(m_pdoc->m_shop.WebServer,
				m_pdoc->m_shop.LicenseKey)) { //;;;
			ctypectrl.EnableWindow(FALSE);
		}
	}
	UpdateData(FALSE);	
}


BOOL CKundenPage3::OnKillActive() 
{
	SaveData();
	return CPropertyPageExt::OnKillActive();
}

void CKundenPage3::SaveData() 
{
	/* Wird beim Speichern des Sheets über this->m_subcatids gespeichert */
	//int index = m_subcat.GetCurSel();
	//m_subcatid = (int)  m_subcat.GetItemDataPtr(index);
	int index = m_haendler.GetCurSel();
	m_haendlerid = (int)  m_haendler.GetItemDataPtr(index);
	m_ctype = ctypectrl.GetCurSel();
}


void CKundenPage3::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_KUNDENNR);
	ASSERT(d1);
	CRect pr;
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_LOGIN);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_PASSWORD);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_SUBCAT);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 70, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_BUTTON1);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(width - 65, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_HAENDLER);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_CTYPE);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);
}


void CKundenPage3::EnableDialog(BOOL show) {
	if (!show) {
			GetDlgItem(IDC_BUTTON1)->EnableWindow(FALSE);
			GetDlgItem(IDC_HAENDLER)->EnableWindow(FALSE);
			GetDlgItem(IDC_CTYPE)->EnableWindow(FALSE);
			GetDlgItem(IDC_SUBCAT)->EnableWindow(FALSE);
			GetDlgItem(IDC_PASSWORD)->EnableWindow(FALSE);
			GetDlgItem(IDC_LOGIN)->EnableWindow(FALSE);
			GetDlgItem(IDC_KUNDENNR)->EnableWindow(FALSE);
			GetDlgItem(IDC_PASSWORD)->EnableWindow(FALSE);
	} else {
			GetDlgItem(IDC_BUTTON1)->EnableWindow(TRUE);
			GetDlgItem(IDC_HAENDLER)->EnableWindow(TRUE);
			GetDlgItem(IDC_CTYPE)->EnableWindow(TRUE);
			GetDlgItem(IDC_SUBCAT)->EnableWindow(TRUE);
			GetDlgItem(IDC_PASSWORD)->EnableWindow(TRUE);
			GetDlgItem(IDC_LOGIN)->EnableWindow(TRUE);
			GetDlgItem(IDC_KUNDENNR)->EnableWindow(TRUE);
			

			if (pISTOOLDOC->m_shop.m_bMD5PWDWorkcenter) {
				GetDlgItem(IDC_PASSWORD)->EnableWindow(FALSE);
				GetDlgItem(IDC_BTN_SETNEWPWD)->ShowWindow(SW_SHOW);
				GetDlgItem(IDC_BTN_SETNEWPWD)->EnableWindow(TRUE);
			} else {
				GetDlgItem(IDC_PASSWORD)->EnableWindow(TRUE);
				GetDlgItem(IDC_BTN_SETNEWPWD)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_BTN_SETNEWPWD)->EnableWindow(FALSE);
			}
	}

	SetData();
}

void CKundenPage3::OnChange() 
{
	UpdateData(TRUE);
	SetModified();
}

void CKundenPage3::OnCloseSubcatCombo() {
	int index = m_subcat.GetCurSel();
	int id = (int) m_subcat.GetItemDataPtr(index);
	if (id != -2) {
		// Einfachauswahl
		m_subcatids.RemoveAll();
		m_subcatids.Add(id);
	} else {
		// Mehrfachauswahl
		/* So lassen wie es ist */
	}
	SetModified();
}

BOOL CKundenPage3::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	
	if (m_ps->user)
		EnableDialog(TRUE);
	else 
		EnableDialog(FALSE);	


	return status;
}


void CKundenPage3::OnBnClickedButton1()
{
	CSubCatSetDlg dlg(&m_subcatids,&(m_pdoc->mysubcatalogs));
	if (IDOK == dlg.DoModal()) {
		Updatelistbox();
		SetModified();
	}
}


void CKundenPage3::Updatelistbox()
{
	m_subcat.EnableWindow();
	m_subcat.ResetContent();
	if (m_subcatids.GetCount() <= 1) {
		POSITION p = m_pdoc->mysubcatalogs.GetHeadPosition();
		int indexsel = m_subcat.InsertString(0,"<Händler-Standardkatalog>");
		m_subcat.SetItemDataPtr(indexsel,(void*) -1);
		if (m_subcatids.IsEmpty()) m_subcatids.Add(-1);
		int i = 1;
		while (p) { 
			CSubCatalog *scat = m_pdoc->mysubcatalogs.GetAt(p);
			CString nr;
			nr.Format("%2d - %s (%s)",scat->subcatid,scat->name,scat->langname);
			int index = m_subcat.InsertString(i,nr);
			if (scat->subcatid == m_subcatids[0]) indexsel = index; 
			m_subcat.SetItemDataPtr(index,(void*) scat->subcatid);
			m_pdoc->mysubcatalogs.GetNext(p);
			++i;
		}
		m_subcat.SetCurSel(indexsel);
	} else {
		int indexsel = m_subcat.InsertString(0,"<Mehrfachauswahl>");
		m_subcat.SetItemDataPtr(indexsel,(void*) -2);
		m_subcat.SetCurSel(0);
		m_subcat.EnableWindow(FALSE);
	}
	
	UpdateData(FALSE);	
}

#include "InputBox.h"
void CKundenPage3::OnBnClickedBtnSetnewpwd()
{
	CString input = "";
	CInputBox inputBox(&input);
	if (inputBox.DoModal() == IDOK) {
		m_password = CUtil::EncryptUserPassword(input);
	}
}


//-----------------------------------------------------------------
#include "CatAttrib.h"
#include ".\kundenpage3.h"

IMPLEMENT_DYNCREATE(CKundenPage4, CPropertyPage)

CKundenPage4::CKundenPage4() : CPropertyPageExt(CKundenPage4::IDD)
{
	//{{AFX_DATA_INIT(CKundenPage4)
	//}}AFX_DATA_INIT
	m_pBuffer = NULL;
	m_list1.SetModifiedFlag(&m_bLoaded);
}

CKundenPage4::~CKundenPage4()
{
}

void CKundenPage4::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CKundenPage4)
	DDX_Control(pDX, IDC_LIST1, m_list1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CKundenPage4, CPropertyPage)
	//{{AFX_MSG_MAP(CKundenPage4)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CKundenPage4 

BOOL CKundenPage4::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();

	m_list1.Initial("Name", 80, "Wert", 280);
	m_list1.m_VorlagenVerz = pISTOOLDOC->m_shop.m_Catalog;

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CKundenPage4::SaveData()
{
	CNVBuffer *p;

	if (m_ps->GetActivePage() == this) {
			BuildBufferFromCtrl();
	}

	p= m_pBuffer;

	if (!usr->extra_attrib_data.IsEmpty()) {
		POSITION pos = usr->extra_attrib_data.GetHeadPosition();
		while(pos && p) { // für alle Data Einträge
			CCatAttribData *ad = usr->extra_attrib_data.GetAt(pos);
			ad->SetValue(p->value,usr);
			p = p->next;
			usr->extra_attrib_data.GetNext(pos);
		}
	}
}

void CKundenPage4::BuildBufferFromCtrl()
{
	CNVBuffer::DeleteBuffer(&m_pBuffer);
	for (int i = 0; i < m_list1.GetItemCount(); i++) {
		CString Name,Value;
		void* dummy;
		void* param;
		OPERATION_TYPE dummy_ot;
		m_list1.GetData(i,dummy_ot, Name, Value, dummy,param);
		CNVBuffer::AddBuffer(&m_pBuffer,Value,(CCatAttribData*) param);	
	}

}


void CKundenPage4::SetInitialBuffer()
{
	CNVBuffer::DeleteBuffer(&m_pBuffer);
	CNVBuffer *p, *np;

	// Wenn user == NULL dann liegt keine gültige Selektion vor.
	if (!m_ps->user) return;

	POSITION pos = usr->extra_attrib_data.GetHeadPosition();
	while(pos) { // für alle Data Einträge
		CCatAttribData * ad = usr->extra_attrib_data.GetAt(pos);
		np = new CNVBuffer;
		if (m_pBuffer) {
			p->next = np;
			p = np;
		} else { // erstes Element
			(m_pBuffer) = np;
			p = np;
		}
		p->value = ad->GetValue();
		p->ad = ad;
		usr->extra_attrib_data.GetNext(pos);
	}
}

BOOL CKundenPage4::IsModified() 
{
	if (m_bLoaded) { //nur wenn Artikel geladen
		if (m_ps->GetActivePage() == this) {
			BuildBufferFromCtrl();
		}
		if (CNVBuffer::AreListsEuqal(&(usr->extra_attrib_data),m_pBuffer))
			return FALSE;
		return TRUE;
	}
	return FALSE;
}

BOOL CKundenPage4::OnKillActive() 
{
	BuildBufferFromCtrl();
	return CPropertyPageExt::OnKillActive();
}

void CKundenPage4::EnableDialog(BOOL show) {
	m_list1.DeleteAllItems();
//	SetInitialBuffer();

	int i = 0;
	CNVBuffer *p;
	p = m_pBuffer;
	while(p) {
        if (p->ad->np->datatype == CCatAttribName::BDD_TEXTNUM)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_TEXT,NULL,p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEHTML)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_FILE_HTML,NULL,p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEIMG)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_FILE_IMG,NULL,p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEMEDIA)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_FILE_MEDIA,NULL,p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_DATE)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_DATE,NULL,p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_TEXTLONG)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_TEXTLONG,NULL,p->ad);
		p = p->next;
		++i;
	}	

	if (!show) {
		m_list1.EnableWindow(false);
	} else {
		m_list1.EnableWindow(true);
	}
}

void CKundenPage4::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_LIST1);
	ASSERT(d1);
	CRect pr;
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);
}


BOOL CKundenPage4::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	
	if (m_ps->user)
		EnableDialog(TRUE);
	else 
		EnableDialog(FALSE);	

	return status;
}
