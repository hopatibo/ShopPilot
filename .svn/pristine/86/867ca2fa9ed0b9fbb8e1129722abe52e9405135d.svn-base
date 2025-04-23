// SeiteFormularPg1.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "catobj.h"
#include "filedialogs.h"
#include "util.h"
#include "pilotini.h"
#include "SeiteFormularSheet.h"
#include "SeiteFormularPg1.h"
#include <stdio.h>
#include <process.h>
#include "util.h"
#include ".\seiteformularpg1.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// 
static bool m_udc2actions[MAXUDC][5] = {
	/* ACHTUNG: ACTION-INDIZES MUESSEN -1 GERECHNET WERDEN! */
	/*	--- Actions ---
		1. Bestellung
		2. Nachricht
		3. Kundendaten Änderung
		4. Neuer Kunde
	*/
	{1, 1, 1, 0, 1},		// udc_newpw
	{1, 1, 1, 0, 1},		// udc_newuser
	{1, 1, 1, 0, 0},		// udc_pwlost
	{1, 1, 1, 1, 0},		// udc_chguserdata
	{1, 0, 0, 0, 0},		// udc_recommend
	{1, 1, 1, 0, 1},		// udc_newuser_autopw
	{1, 1, 1, 0, 1},		// udc_newuser_autopw_check
	{1, 1, 1, 0, 0},		// udc_feedback
	{1, 1, 1, 0, 0},		// udc_condfeedback
	{1, 1, 1, 0, 0},		// udc_auction_data
	{1, 1, 1, 0, 0},		// udc_show_cart
	{1, 1, 1, 0, 1} 		// udc_newuser_singlestep
};

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CSeiteFormularPg1 

IMPLEMENT_DYNCREATE(CSeiteFormularPg1, CPropertyPage)

CSeiteFormularPg1::CSeiteFormularPg1() : CPropertyPage(CSeiteFormularPg1::IDD)
{
	//{{AFX_DATA_INIT(CSeiteFormularPg1)
	m_idnr = _T("");
	m_name = _T("");
	m_template = _T("");
	m_udc = _T("");
	m_description = _T("");
	//}}AFX_DATA_INIT
	m_min_page_nr = START_FORM_PAGE;
	m_max_page_nr = END_FORM_PAGE-1;

}

CSeiteFormularPg1::~CSeiteFormularPg1()
{
}

void CSeiteFormularPg1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSeiteFormularPg1)
	DDX_Text(pDX, IDC_IDNR,m_iidnr);
	DDV_MinMaxInt(pDX, m_iidnr, m_min_page_nr, m_max_page_nr);
	DDX_Text(pDX, IDC_NAME, m_name);
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_CBString(pDX, IDC_UDC, m_udc);
	DDX_Text(pDX, IDC_DESCRIPTION3, m_description);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSeiteFormularPg1, CPropertyPage)
	//{{AFX_MSG_MAP(CSeiteFormularPg1)
	ON_BN_CLICKED(IDC_EDIT1, OnEdit1)
	ON_BN_CLICKED(IDC_VORL_AUSW1, OnVorlAusw1)
	ON_CBN_SELCHANGE(IDC_UDC, OnSelchangeUDC)
	//}}AFX_MSG_MAP
	ON_EN_CHANGE(IDC_IDNR, OnEnChangeIdnr)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSeiteFormularPg1 


void CSeiteFormularPg1::OnEdit1() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}

void CSeiteFormularPg1::OnVorlAusw1() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}


BOOL CSeiteFormularPg1::OnKillActive() 
{
	UpdateData();
 	CString temp;
	temp.Format("%d",m_iidnr);
	//  Seitennummer geändert ?

	if ((m_old_idnr != temp) && !m_new_form)  { // nicht bei Neuanlage
		if (AfxMessageBox("Achtung: Sie haben die Seitennummer verändert.\n\
Sie müssen in diesem Fall die Datenbank neu anlegen\n\
Möchten Sie die Änderung beibehalten ?", MB_YESNO | MB_ICONQUESTION) != IDYES) 

		return 0;

		POSITION p = pISTOOLDOC->mypages.GetHeadPosition();
		while (p) {
			CPage *page = pISTOOLDOC->mypages.GetAt(p);
			if (strcmp(page->GetIdNr(),temp) == 0){

				AfxMessageBox("Achtung: Seitennummer ist schon in Verwendung\n\
Wählen Sie eine andere Nummer!", MB_ICONSTOP); 
		
				return 0;
				
			}
			pISTOOLDOC->mypages.GetNext(p);
		}

		page->setIdNr(m_idnr);
		m_idnr = temp;
		CItem *item = page->GetItem();
		while (item) { // Referenz bei vorhandenen Artikel abgleichen
			item->setPageRef(m_idnr);
			item = item->GetNext();
		}
        
		p = pISTOOLDOC->mypages.GetHeadPosition();
		while (p) {
			CPage *page = pISTOOLDOC->mypages.GetAt(p);
			if (strcmp(page->GetPageRef(),m_old_idnr) == 0){
				page->setPageRef(m_idnr);
			}
			pISTOOLDOC->mypages.GetNext(p);
		}

		p = pISTOOLDOC->myforms.GetHeadPosition();
		while (p) {
			CFormObj *form = pISTOOLDOC->myforms.GetAt(p);
			if (strcmp(form->GetNextPage(),m_old_idnr) == 0){
				form->SetNextPage(m_idnr);
			}
			if (strcmp(form->GetPageRef(),m_old_idnr) == 0){
				form->setPageRef(m_idnr);
			}
			pISTOOLDOC->myforms.GetNext(p);
		}
		pISTOOLDOC->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_PGID,DBX_BOTH);
	}

	return CPropertyPage::OnKillActive();
}



BOOL CSeiteFormularPg1::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	m_iidnr = atoi(m_idnr);
	m_old_idnr = m_idnr;

	CIstoolDoc* pdoc = ((CSeiteFormularSheet*) GetParent())->m_pdoc;

	CComboBox *cb =	(CComboBox*) GetDlgItem(IDC_UDC);
	// Feedback auch ohne Forms Lizenz
	for(int i = 0;i < MAXUDC;++i) {
		if (CUtil::LicenseGetOptionb(pdoc->m_shop.WebServer,pdoc->m_shop.LicenseKey)) {
			int index = cb->AddString(pdoc->m_shop.all_udcs[i].Name);
			cb->SetItemData(index,i);
		} else {
			if (pdoc->m_shop.all_udcs[i].Name == (CString) "udc_feedback") {
				int index = cb->AddString(pdoc->m_shop.all_udcs[i].Name);
				cb->SetItemData(index,i);
			}
		}
	}

	cb->SetCurSel(0);
	
	CStatic *text = (CStatic*) GetDlgItem(IDC_DESCRIPTION);
	UpdateData(FALSE);

	int index = cb->GetCurSel();
	int i = cb->GetItemData(index);
	if (i != -1)
		text->SetWindowText(pdoc->m_shop.all_udcs[i].Description);
	else 
		text->SetWindowText("");

	if (m_new_form) {  // bei Neuanlage  darf Nummer nicht eingegeben werden
		CEdit* w = (CEdit*) GetDlgItem(IDC_IDNR);
		w->EnableWindow(FALSE);
		w->SetReadOnly(TRUE);
		m_min_page_nr = 0;
	}

	OnSelchangeUDC();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CSeiteFormularPg1::OnSelchangeUDC() {
	CStatic *text = (CStatic*) GetDlgItem(IDC_DESCRIPTION);

	CIstoolDoc* pdoc = ((CSeiteFormularSheet*) GetParent())->m_pdoc;

	CComboBox *cb = (CComboBox*) GetDlgItem(IDC_UDC);
	int index = cb->GetCurSel();
	int i = cb->GetItemData(index);

	if (i != -1)
		text->SetWindowText(pdoc->m_shop.all_udcs[i].Description);
	else 
		text->SetWindowText("");

	((CSeiteFormularSheet*) GetParent())->SetSheet(i);
}

/////////////////////////////////////////////////////////////////////////////7

IMPLEMENT_DYNCREATE(CSeiteFormularPg2, CPropertyPage)

CSeiteFormularPg2::CSeiteFormularPg2(int CaptionID) : CPropertyPage(CSeiteFormularPg2::IDD, CaptionID)
, m_actiontempl(_T(""))
{
	//{{AFX_DATA_INIT(CSeiteFormularPg2)
		// HINWEIS: Der Klassen-Assistent fügt hier Elementinitialisierung ein
	//}}AFX_DATA_INIT
}

CSeiteFormularPg2::~CSeiteFormularPg2()
{
}

void CSeiteFormularPg2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSeiteFormularPg2)
	DDX_Text(pDX, IDC_MAILVORLAGEHAENDLER, m_mailhaendler);
	DDX_Text(pDX, IDC_MAILVORLAGEKUNDE, m_mailkunde);
	DDX_Control(pDX, IDC_COMBOINFO, m_nextpage);
	DDX_Text(pDX, IDC_BETREFF, m_betreff);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_ACTIONTEMPL, m_actiontempl);
	DDX_Control(pDX, IDC_ACTIONTYPE, m_actiontype_ctrl);
}


BEGIN_MESSAGE_MAP(CSeiteFormularPg2, CPropertyPage)
	//{{AFX_MSG_MAP(CSeiteFormularPg2)
	ON_BN_CLICKED(IDC_EDIT1, OnEdit1)
	ON_BN_CLICKED(IDC_VORL_AUSW1, OnVorlAusw1)
	ON_BN_CLICKED(IDC_EDIT2, OnEdit2)
	ON_BN_CLICKED(IDC_VORL_AUSW2, OnVorlAusw2)
	//}}AFX_MSG_MAP
	ON_CBN_SELCHANGE(IDC_ACTIONTYPE, OnCbnSelchangeActiontype)
	ON_BN_CLICKED(IDC_EDIT5, OnBnClickedEdit5)
	ON_BN_CLICKED(IDC_VORL_AUSW3, OnBnClickedVorlAusw3)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSeiteFormularPg2 

BOOL CSeiteFormularPg2::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();

	CIstoolDoc* pdoc = ((CSeiteFormularSheet*) GetParent())->m_pdoc;
	CPage* p;
	POSITION pos = pdoc->mypages.GetHeadPosition();
	int selindex = -1;
	while(pos) {
		p = pdoc->mypages.GetAt(pos);
		if (p->GetIntIdNr() >= START_INFO_PAGE) {
			int index = m_nextpage.AddString((CString)p->GetIdNr() + " " + p->GetDescription());
			m_nextpage.SetItemData(index,(long)p);
			if (m_nextid == (CString) p->GetIdNr()) 
				selindex = index;
		}
		pdoc->mypages.GetNext(pos);
	}
	if (selindex >= 0) m_nextpage.SetCurSel(selindex); 

	int i;	
	for(i = 0;i < MAXUDC;++i) {
		if(pdoc->m_shop.all_udcs[i].Name == ((CSeiteFormularSheet*) GetParent())->m_fpage1->m_udc)
			break;
	}

	CString nm1 = pdoc->m_shop.all_udcs[i].Reactions[0]->nameofmail1;
	CString nm2 = pdoc->m_shop.all_udcs[i].Reactions[0]->nameofmail2;
	CString nsu = pdoc->m_shop.all_udcs[i].Reactions[0]->nameofsubj;

	CStatic *st;
	st = (CStatic*) GetDlgItem(IDC_TEXTMAILHAENDLER);
	if (!nm1.IsEmpty()) {
		st->SetWindowText(nm1);
	} else {
		st->ShowWindow(SW_HIDE);//verstecken
		((CWnd*) GetDlgItem(IDC_MAILVORLAGEHAENDLER))->ShowWindow(SW_HIDE);
		((CWnd*) GetDlgItem(IDC_EDIT1))->ShowWindow(SW_HIDE);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW1))->ShowWindow(SW_HIDE);
	}

	st = (CStatic*) GetDlgItem(IDC_TEXTMAILKUNDE);
	if (!nm2.IsEmpty()) {
		st->SetWindowText(nm2);
	} else {
		st->ShowWindow(SW_HIDE);//verstecken
		((CWnd*) GetDlgItem(IDC_MAILVORLAGEKUNDE))->ShowWindow(SW_HIDE);
		((CWnd*) GetDlgItem(IDC_EDIT2))->ShowWindow(SW_HIDE);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW2))->ShowWindow(SW_HIDE);
	}

	st = (CStatic*) GetDlgItem(IDC_TEXTBETREFF);
	if (!nsu.IsEmpty()) {
		st->SetWindowText(nsu);
	} else {
		st->ShowWindow(SW_HIDE);//verstecken
		((CWnd*) GetDlgItem(IDC_BETREFF))->ShowWindow(SW_HIDE);
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CSeiteFormularPg2::OnOK() {
	int index = m_nextpage.GetCurSel();
	if (index >= 0) {
		CPage* p = (CPage*) m_nextpage.GetItemData(index);
		m_nextid = p->GetIdNr();
	} else m_nextid = "";
	index = m_actiontype_ctrl.GetItemData(m_actiontype_ctrl.GetCurSel());
	if (index >= 0) {
		m_actiontype_nr = index;
	} else {
		m_actiontype_nr = 0;
	}
}

void CSeiteFormularPg2::OnEdit1() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_mailhaendler);
}

void CSeiteFormularPg2::OnVorlAusw1() 
{
	UpdateData();
	char *filter ="Mail-Vorlage (*.txt)|*.txt|HTML-Mail Vorlage (*.html,*.htm)|*.htm;*.html|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz + "\\*.txt",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	if (fd.DoModal() == IDOK)
		m_mailhaendler=CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);

	UpdateData(FALSE);
	
}


void CSeiteFormularPg2::OnEdit2() 
{
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_mailkunde);
}

void CSeiteFormularPg2::OnVorlAusw2() 
{
	UpdateData();
	char *filter ="Mail-Vorlage (*.txt)|*.txt|HTML-Mail Vorlage (*.html,*.htm)|*.htm;*.html|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz + "\\*.txt",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	if (fd.DoModal() == IDOK)
		m_mailkunde=CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);

	UpdateData(FALSE);
}

void CSeiteFormularPg2::OnCbnSelchangeActiontype()
{
	UpdateData();
	int index = m_actiontype_ctrl.GetItemData(m_actiontype_ctrl.GetCurSel());
	if (index >= 0) {
		m_actiontype_nr = index;
	} else {
		m_actiontype_nr = 0;
	}

	if (m_actiontype_nr == 0) {
		((CWnd*) GetDlgItem(IDC_ACTIONTEMPL))->EnableWindow(FALSE);
		((CWnd*) GetDlgItem(IDC_EDIT5))->EnableWindow(FALSE);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW3))->EnableWindow(FALSE);
	} else { 
		((CWnd*) GetDlgItem(IDC_ACTIONTEMPL))->EnableWindow(TRUE);
		((CWnd*) GetDlgItem(IDC_EDIT5))->EnableWindow(TRUE);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW3))->EnableWindow(TRUE);
	}
}


void CSeiteFormularPg2::OnBnClickedEdit5()
{
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_actiontempl);
}

void CSeiteFormularPg2::OnBnClickedVorlAusw3()
{
	UpdateData();
	char *filter ="XML-Vorlage (*.xml)|*.xml|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz + "\\*.xml",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	if (fd.DoModal() == IDOK)
		m_actiontempl=CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);

	UpdateData(FALSE);
}


///////////////////////////////////////////////////////////////////////////////////////////
IMPLEMENT_DYNCREATE(CSeiteFormularPg3, CPropertyPage)

CSeiteFormularPg3::CSeiteFormularPg3(int CaptionID) : CPropertyPage(CSeiteFormularPg3::IDD, CaptionID)
{
	//{{AFX_DATA_INIT(CSeiteFormularPg3)
	//}}AFX_DATA_INIT
}

CSeiteFormularPg3::~CSeiteFormularPg3()
{
}

void CSeiteFormularPg3::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSeiteFormularPg3)
	DDX_Text(pDX, IDC_MAILVORLAGEHAENDLER, m_mailhaendler);
	DDX_Text(pDX, IDC_MAILVORLAGEKUNDE, m_mailkunde);
	DDX_Control(pDX, IDC_COMBOINFO, m_nextpage);
	DDX_Text(pDX, IDC_BETREFF, m_betreff);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_ACTIONTEMPL, m_actiontempl);
	DDX_Control(pDX, IDC_ACTIONTYPE, m_actiontype_ctrl);
}


BEGIN_MESSAGE_MAP(CSeiteFormularPg3, CPropertyPage)
	//{{AFX_MSG_MAP(CSeiteFormularPg3)
	ON_BN_CLICKED(IDC_EDIT1, OnEdit1)
	ON_BN_CLICKED(IDC_VORL_AUSW1, OnVorlAusw1)
	ON_BN_CLICKED(IDC_EDIT2, OnEdit2)
	ON_BN_CLICKED(IDC_VORL_AUSW2, OnVorlAusw2)
	//}}AFX_MSG_MAP
	ON_CBN_SELCHANGE(IDC_ACTIONTYPE, OnCbnSelchangeActiontype)
	ON_BN_CLICKED(IDC_EDIT5, OnBnClickedEdit5)
	ON_BN_CLICKED(IDC_VORL_AUSW3, OnBnClickedVorlAusw3)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSeiteFormularPg3 

BOOL CSeiteFormularPg3::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	CIstoolDoc* pdoc = ((CSeiteFormularSheet*) GetParent())->m_pdoc;
	CPage* p;
	POSITION pos = pdoc->mypages.GetHeadPosition();
	int selindex = -1;
	while(pos) {
		p = pdoc->mypages.GetAt(pos);
		if (p->GetIntIdNr() >= START_INFO_PAGE) {
			int index = m_nextpage.AddString((CString)p->GetIdNr() + " " + p->GetDescription());
			m_nextpage.SetItemData(index,(long)p);
			if (m_nextid == (CString) p->GetIdNr()) 
				selindex = index;
		}
		pdoc->mypages.GetNext(pos);
	}
	if (selindex >= 0) m_nextpage.SetCurSel(selindex); 
	int i;
	for( i = 0;i < MAXUDC;++i) {
		if(pdoc->m_shop.all_udcs[i].Name == ((CSeiteFormularSheet*) GetParent())->m_fpage1->m_udc)
			break;
	}

	CString nm1 = pdoc->m_shop.all_udcs[i].Reactions[1]->nameofmail1;
	CString nm2 = pdoc->m_shop.all_udcs[i].Reactions[1]->nameofmail2;
	CString nsu = pdoc->m_shop.all_udcs[i].Reactions[1]->nameofsubj;

	CStatic *st;
	st = (CStatic*) GetDlgItem(IDC_TEXTMAILHAENDLER);
	if (!nm1.IsEmpty()) {
		st->SetWindowText(nm1);
	} else {
		st->ShowWindow(SW_HIDE);//verstecken
		((CWnd*) GetDlgItem(IDC_MAILVORLAGEHAENDLER))->ShowWindow(SW_HIDE);
		((CWnd*) GetDlgItem(IDC_EDIT1))->ShowWindow(SW_HIDE);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW1))->ShowWindow(SW_HIDE);
	}

	st = (CStatic*) GetDlgItem(IDC_TEXTMAILKUNDE);
	if (!nm2.IsEmpty()) {
		st->SetWindowText(nm2);
	} else {
		st->ShowWindow(SW_HIDE);//verstecken
		((CWnd*) GetDlgItem(IDC_MAILVORLAGEKUNDE))->ShowWindow(SW_HIDE);
		((CWnd*) GetDlgItem(IDC_EDIT2))->ShowWindow(SW_HIDE);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW2))->ShowWindow(SW_HIDE);
	}

	st = (CStatic*) GetDlgItem(IDC_TEXTBETREFF);
	if (!nsu.IsEmpty()) {
		st->SetWindowText(nsu);
	} else {
		st->ShowWindow(SW_HIDE);//verstecken
		((CWnd*) GetDlgItem(IDC_BETREFF))->ShowWindow(SW_HIDE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CSeiteFormularPg3::OnOK() {
	int index = m_nextpage.GetCurSel();
	if (index >= 0) {
		CPage* p = (CPage*) m_nextpage.GetItemData(index);
		m_nextid = p->GetIdNr();
	} else m_nextid = "";
	index = m_actiontype_ctrl.GetItemData(m_actiontype_ctrl.GetCurSel());
	if (index >= 0) {
		m_actiontype_nr = index;
	} else {
		m_actiontype_nr = 0;
	}
}


void CSeiteFormularPg3::OnVorlAusw1() 
{
	UpdateData();
	char *filter ="Mail-Vorlage (*.txt)|*.txt|HTML-Mail Vorlage (*.html,*.htm)|*.htm;*.html|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz + "\\*.txt",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	if (fd.DoModal() == IDOK)
		m_mailhaendler=CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);

	UpdateData(FALSE);
	
}

void CSeiteFormularPg3::OnEdit1() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_mailhaendler);
}

void CSeiteFormularPg3::OnVorlAusw2() 
{
	UpdateData();
	char *filter ="Mail-Vorlage (*.txt)|*.txt|HTML-Mail Vorlage (*.html,*.htm)|*.htm;*.html|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz + "\\*.txt",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	if (fd.DoModal() == IDOK)
		m_mailkunde=CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);

	UpdateData(FALSE);
}

void CSeiteFormularPg3::OnEdit2() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_mailkunde);
}


void CSeiteFormularPg3::OnCbnSelchangeActiontype()
{
	UpdateData();
	int index = m_actiontype_ctrl.GetItemData(m_actiontype_ctrl.GetCurSel());
	if (index >= 0) {
		m_actiontype_nr = index;
	} else {
		m_actiontype_nr = 0;
	}

	if (m_actiontype_nr == 0) {
		((CWnd*) GetDlgItem(IDC_ACTIONTEMPL))->EnableWindow(FALSE);
		((CWnd*) GetDlgItem(IDC_EDIT5))->EnableWindow(FALSE);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW3))->EnableWindow(FALSE);
	} else { 
		((CWnd*) GetDlgItem(IDC_ACTIONTEMPL))->EnableWindow(TRUE);
		((CWnd*) GetDlgItem(IDC_EDIT5))->EnableWindow(TRUE);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW3))->EnableWindow(TRUE);
	}
}


void CSeiteFormularPg3::OnBnClickedEdit5()
{
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_actiontempl);
}

void CSeiteFormularPg3::OnBnClickedVorlAusw3()
{
	UpdateData();
	char *filter ="XML-Vorlage (*.xml)|*.xml|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz + "\\*.xml",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	if (fd.DoModal() == IDOK)
		m_actiontempl=CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);

	UpdateData(FALSE);
}

BOOL CSeiteFormularPg1::OnSetActive()
{
	

	return CPropertyPage::OnSetActive();
}

BOOL CSeiteFormularPg2::OnSetActive()
{
	m_actiontype_ctrl.ResetContent();

	// Nur mit Forms
	if (CUtil::LicenseGetOptionb(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey)) {
		//m_udc2actions
		CComboBox *cb = (CComboBox*) ((CSeiteFormularSheet*)this->GetParent())->m_fpage1->GetDlgItem(IDC_UDC);
		VERIFY(cb);
		int nCurUDC = cb->GetItemData(cb->GetCurSel());

		for (int i=0; i < MAX_ACTIONTYPES; ++i) {
			if (m_udc2actions[nCurUDC][i]) {
				int nActIndex = m_actiontype_ctrl.InsertString(-1,actiontypes[i].text);
				m_actiontype_ctrl.SetItemData(nActIndex, i);
				if (i == m_actiontype_nr) { m_actiontype_ctrl.SetCurSel(nActIndex); }
			}
		}

		int nNowSelected = m_actiontype_ctrl.GetCurSel();
		if (nNowSelected != -1) {
			m_actiontype_nr = m_actiontype_ctrl.GetItemData(nNowSelected);
		} else {
			m_actiontype_nr = 0;
			m_actiontype_ctrl.SetCurSel(0);
		}

		((CWnd*) GetDlgItem(IDC_EDIT5))->EnableWindow(m_actiontype_nr);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW3))->EnableWindow(m_actiontype_nr);
		((CWnd*) GetDlgItem(IDC_ACTIONTEMPL))->EnableWindow(m_actiontype_nr);
	} else {
		((CWnd*) GetDlgItem(IDC_ACTIONTYPE))->EnableWindow(FALSE);
		((CWnd*) GetDlgItem(IDC_EDIT5))->EnableWindow(FALSE);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW3))->EnableWindow(FALSE);
		((CWnd*) GetDlgItem(IDC_ACTIONTEMPL))->EnableWindow(FALSE);
	}

	return CPropertyPage::OnSetActive();
}

BOOL CSeiteFormularPg3::OnSetActive()
{
	m_actiontype_ctrl.ResetContent();

	// Nur mit Forms
	if (CUtil::LicenseGetOptionb(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey)) {
		//m_udc2actions
		CComboBox *cb = (CComboBox*) ((CSeiteFormularSheet*)this->GetParent())->m_fpage1->GetDlgItem(IDC_UDC);
		VERIFY(cb);
		int nCurUDC = cb->GetItemData(cb->GetCurSel());

		for (int i=0; i < MAX_ACTIONTYPES; ++i) {
			if (m_udc2actions[nCurUDC][i]) {
				int nActIndex = m_actiontype_ctrl.InsertString(-1,actiontypes[i].text);
				m_actiontype_ctrl.SetItemData(nActIndex, i);
				if (i == m_actiontype_nr) { m_actiontype_ctrl.SetCurSel(nActIndex); }
			}
		}

		int nNowSelected = m_actiontype_ctrl.GetCurSel();
		if (nNowSelected != -1) {
			m_actiontype_nr = m_actiontype_ctrl.GetItemData(nNowSelected);
		} else {
			m_actiontype_nr = 0;
			m_actiontype_ctrl.SetCurSel(0);
		}

		((CWnd*) GetDlgItem(IDC_EDIT5))->EnableWindow(m_actiontype_nr);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW3))->EnableWindow(m_actiontype_nr);
		((CWnd*) GetDlgItem(IDC_ACTIONTEMPL))->EnableWindow(m_actiontype_nr);
	} else {
		((CWnd*) GetDlgItem(IDC_ACTIONTYPE))->EnableWindow(FALSE);
		((CWnd*) GetDlgItem(IDC_EDIT5))->EnableWindow(FALSE);
		((CWnd*) GetDlgItem(IDC_VORL_AUSW3))->EnableWindow(FALSE);
		((CWnd*) GetDlgItem(IDC_ACTIONTEMPL))->EnableWindow(FALSE);
	}

	return CPropertyPage::OnSetActive();
}


void CSeiteFormularPg1::OnEnChangeIdnr()
{
	// TODO:  Falls dies ein RICHEDIT-Steuerelement ist, wird das Kontrollelement
	// diese Benachrichtigung nicht senden, es sei denn, Sie setzen den CPropertyPage::OnInitDialog() außer Kraft.
	// Funktion und Aufruf CRichEditCtrl().SetEventMask()
	// mit dem ENM_CHANGE-Flag ORed in der Eingabe.

	// TODO:  Fügen Sie hier Ihren Code für die Kontrollbenachrichtigungsbehandlung ein.
}
