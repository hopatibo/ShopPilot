#include "stdafx.h"
#include "ItemPage3.h"

#include "FileDialogs.h"
#include "Istool.h"
#include "ItemSheet.h"
#include "catobj.h"
#include "IstoolDoc.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "HTMLEditor/crtview.h"
#include "pilotini.h"
#include <process.h>
#include ".\itempage3.h"
#include "texteditorpopup.h"
#include "util.h"


#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CItemPage3, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CItemPage3
CItemPage3::CItemPage3() : CPropertyPageExt(CItemPage3::IDD)
, m_seo_url(_T(""))
{
	m_editid = IDC_ZTEXT;
	//{{AFX_DATA_INIT(CItemPage3)
	m_ztext = _T("");
	m_listbox1 = _T("");
	m_listbox2 = _T("");
	//}}AFX_DATA_INIT
	m_pdoc = pISTOOLDOC;
}

CItemPage3::~CItemPage3()
{
}

void CItemPage3::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemPageOld3)
	DDX_Text(pDX, IDC_ZTEXT, m_ztext);
	DDX_CBString(pDX, IDC_LISTBOX1, m_listbox1);
	DDX_CBString(pDX, IDC_LISTBOX2, m_listbox2);
	DDX_Control(pDX, IDC_E1, m_ctrlE1);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_SEO_URL, m_seo_url);
}


BEGIN_MESSAGE_MAP(CItemPage3, CPropertyPage)
	//{{AFX_MSG_MAP(CItemPage3)
	ON_CBN_CLOSEUP(IDC_LISTBOX1, OnCloseupListbox1)
	ON_CBN_CLOSEUP(IDC_LISTBOX2, OnCloseupListbox2)
	ON_EN_CHANGE(IDC_ZTEXT, OnChange)
	ON_CBN_EDITUPDATE(IDC_LISTBOX1, OnEditupdateListbox1)
	ON_CBN_EDITUPDATE(IDC_LISTBOX2, OnEditupdateListbox2)
	ON_EN_SETFOCUS(IDC_ZTEXT,OnSetfocusZtext)
	//}}AFX_MSG_MAP
	ON_CBN_SELENDOK(IDC_LISTBOX1, OnCbnSelendokListbox1)
	ON_CBN_SELENDOK(IDC_LISTBOX2, OnCbnSelendokListbox2)
	ON_STN_CLICKED(IDC_E1, OnStnClickedE1)
END_MESSAGE_MAP()

BOOL CItemPage3::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();

	m_ctrlE1.ActivateTooltip("Texteditor öffnen");
	
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CItemPage3::UpdateListbox() 
{
	CComboBox *co1 = (CComboBox*) GetDlgItem(IDC_LISTBOX1);
	CComboBox *co2 = (CComboBox*) GetDlgItem(IDC_LISTBOX2);
	co1->ResetContent();
	co2->ResetContent();
	POSITION l = m_pdoc->myalists.GetHeadPosition();
	while (l) { 
		CAList* pl = m_pdoc->myalists.GetAt(l);
		co1->AddString(pl->GetIdNr());
		co2->AddString(pl->GetIdNr());
		m_pdoc->myalists.GetNext(l);
	}
	if (!m_listbox1.IsEmpty()) {
		co1->SelectString(0, m_listbox1);
	}
	if (!m_listbox2.IsEmpty()) {
		co2->SelectString(0, m_listbox2);
	}
}


void CItemPage3::EnableDialog(BOOL show) {
	if (!show) {
		GetDlgItem(IDC_LISTBOX1)->EnableWindow(false);
		GetDlgItem(IDC_LISTBOX2)->EnableWindow(false);
		GetDlgItem(IDC_ZTEXT)->EnableWindow(false);
		GetDlgItem(IDC_SEO_URL)->EnableWindow(false);
	} else {
		UpdateListbox();
		GetDlgItem(IDC_LISTBOX1)->EnableWindow(true);
		GetDlgItem(IDC_LISTBOX2)->EnableWindow(true);
		GetDlgItem(IDC_ZTEXT)->EnableWindow(true);
		GetDlgItem(IDC_SEO_URL)->EnableWindow(true);
	}

 	CIstoolDoc *p_doc = pISTOOLDOC; // Disable wenn kein Satic Builder lizenziert
	if (!CUtil::LicenseGetStaticBuilder(p_doc->m_shop.WebServer,p_doc->m_shop.LicenseKey)) {
	    GetDlgItem(IDC_SEO_URL)->EnableWindow(FALSE);
	}
	UpdateData(false);
}

void CItemPage3::OnCloseupListbox1() 
{
	UpdateData(true);
	SetModified(TRUE);

}

void CItemPage3::OnCloseupListbox2() 
{
	UpdateData(true);
	SetModified();
}

/////////////////////////////////////////////////////////////////////////////
//	Ctrls in der Breite anpassen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		width			Breite des Fensters!
/////////////////////////////////////////////////////////////////////////////
void CItemPage3::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_ZTEXT);
	
	// Differenz zum linken Rand berechnen
	CRect r;
	CWnd* pparent = GetParent();
	ASSERT(pparent);
	pparent->GetWindowRect(&r);
		
	CRect pr;
	d1->GetWindowRect(&pr);

	ScreenToClient(&pr);
    pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d1->MoveWindow(&pr);


	d1 = GetDlgItem(IDC_SEO_URL);
	// Differenz zum linken Rand berechnen
    pparent = GetParent();
	pparent->GetWindowRect(&r);
		
	d1->GetWindowRect(&pr);

	ScreenToClient(&pr);
    pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d1->MoveWindow(&pr);

}

BOOL CItemPage3::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	if (m_ps->m_pdoc->m_pRightView->m_pEditView->m_pSite) {
			m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
			CString txt;
			GetDlgItem(m_editid)->GetWindowText(txt);
			// Text des Feldes in CCEditView eintragen
			m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
	}
	if (m_ps->GetItem()) {
		EnableDialog(!m_ps->GetItem()->GetLink());
		UpdateListbox();
	} 
	else 
		EnableDialog(FALSE);

	GetDlgItem(IDC_LISTBOX_1)->SetWindowText(
		Cpilotini::GetProjectProfileString("aliases",DN_LISTE1)
	);
	GetDlgItem(IDC_LISTBOX_2)->SetWindowText(
		Cpilotini::GetProjectProfileString("aliases",DN_LISTE2)
	);
	GetDlgItem(IDC_ZUSATZTEXT)->SetWindowText(
		Cpilotini::GetProjectProfileString("aliases",DN_ZUSATZT)
	);


	UpdateData(TRUE);

	return status;	
}

void CItemPage3::OnChange() 
{
	UpdateData();

	SetModified();
}

void CItemPage3::OnEditupdateListbox1() 
{
	SetModified();
}

void CItemPage3::OnEditupdateListbox2() 
{
	SetModified();
}

void CItemPage3::OnSetfocusZtext() {
	m_editid = IDC_ZTEXT;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
	// Text des Feldes in CCEditView eintragen
	m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
}

BOOL CItemPage3::OnKillActive() 
{
	// TODO: Speziellen Code hier einfügen und/oder Basisklasse aufrufen
	UpdateData();
	return CPropertyPage::OnKillActive();
}

void CItemPage3::OnCbnSelendokListbox1()
{
	UpdateData();

	SetModified();
}

void CItemPage3::OnCbnSelendokListbox2()
{
	UpdateData();

	SetModified();
}

void CItemPage3::OnStnClickedE1()
{
	UpdateData(TRUE);
	CTextEditorPopup dlg(&this->m_ztext, m_ps->m_pdoc, "Artikel " + (CString)m_ps->GetItem()->GetIdNr()  + ": Zusatztext");
	if (dlg.DoModal() == IDOK) {
		SetModified(dlg.GetModify());
		m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(m_ztext);
		UpdateData(FALSE);
	}
}
