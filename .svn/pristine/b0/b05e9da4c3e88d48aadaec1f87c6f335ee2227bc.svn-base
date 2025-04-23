#include "stdafx.h"
#include "ItemGSPage4.h"

#include "FileDialogs.h"
#include "Istool.h"
#include "ItemSheet.h"
#include "catobj.h"
#include "catattrib.h"
#include "IstoolDoc.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "HTMLEditor/crtview.h"
#include <process.h>
#include "util.h"
#include "pilotini.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CItemGSPage4, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CItemGSPage4


CItemGSPage4::CItemGSPage4() : CPropertyPageExt(CItemGSPage4::IDD)
{
	//{{AFX_DATA_INIT(CItemGSPage4)
	//}}AFX_DATA_INIT
	m_editid = IDC_DESCRIPTION;
	SetModified(FALSE);
}

CItemGSPage4::~CItemGSPage4()
{
}


void CItemGSPage4::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemPageOld1)
	DDX_Text(pDX, IDC_DESCRIPTION, m_description);
	DDX_Text(pDX, IDC_PICTURE, m_picture);
	DDX_Text(pDX, IDC_DESCRIPTION2, m_ergaenz1);
	DDX_Text(pDX, IDC_DESCRIPTION3, m_ergaenz2);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CItemGSPage4, CPropertyPage)
	//{{AFX_MSG_MAP(CItemGSPage4)
	ON_BN_CLICKED(IDC_BILD_AUSW, OnBildAusw)
	ON_BN_CLICKED(IDC_EDITBILD, OnEditbild)
	ON_EN_CHANGE(IDC_IDNR, OnChange)
	ON_EN_SETFOCUS(IDC_DESCRIPTION, OnSetfocusDescription)
	ON_EN_SETFOCUS(IDC_DESCRIPTION2, OnSetfocusDescription2)
	ON_EN_SETFOCUS(IDC_DESCRIPTION3, OnSetfocusDescription3)
	ON_CBN_EDITUPDATE(IDC_STEUERSATZ, OnChange)
	ON_EN_CHANGE(IDC_PRICE, OnChange)
	ON_EN_CHANGE(IDC_PICTURE, OnChange)
	ON_EN_CHANGE(IDC_DESCRIPTION, OnChange)
	ON_EN_CHANGE(IDC_DESCRIPTION2, OnChange)
	ON_EN_CHANGE(IDC_DESCRIPTION3, OnChange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()




void CItemGSPage4::OnBildAusw() {
	UpdateData(true);
	CString temp = m_picture;
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_picture);
	UpdateData(FALSE);
	if (temp != m_picture) OnChange();
}

void CItemGSPage4::OnEditbild() 
{
	CString p,a;
	UpdateData(true);
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_picture);
}


BOOL CItemGSPage4::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();

	CWnd* d1 = GetDlgItem(IDC_DESCRIPTION);
	CWnd* d2 = GetDlgItem(IDC_DESCRIPTION2);
	CWnd* d3 = GetDlgItem(IDC_DESCRIPTION3);
	d1->RedrawWindow();
	d2->RedrawWindow();
	d3->RedrawWindow();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

/////////////////////////////////////////////////////////////////////////////
//	Felder (de)aktivieren
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		show			Aktivieren wenn true, sonst deaktivieren
/////////////////////////////////////////////////////////////////////////////
void CItemGSPage4::EnableDialog(BOOL show) {
	if (!show) {
		GetDlgItem(IDC_PICTURE)->EnableWindow(false);
		GetDlgItem(IDC_EDITBILD)->EnableWindow(false);
		GetDlgItem(IDC_BILD_AUSW)->EnableWindow(false);
		GetDlgItem(IDC_DESCRIPTION)->EnableWindow(false);
		GetDlgItem(IDC_DESCRIPTION2)->EnableWindow(false);
		GetDlgItem(IDC_DESCRIPTION3)->EnableWindow(false);
	} 	else  {
		GetDlgItem(IDC_PICTURE)->EnableWindow(true);
		GetDlgItem(IDC_EDITBILD)->EnableWindow(true);
		GetDlgItem(IDC_BILD_AUSW)->EnableWindow(true);
		GetDlgItem(IDC_DESCRIPTION)->EnableWindow(true);
		GetDlgItem(IDC_DESCRIPTION2)->EnableWindow(true);
		GetDlgItem(IDC_DESCRIPTION3)->EnableWindow(true);
	}
}


/////////////////////////////////////////////////////////////////////////////
//	Ctrls in der Breite anpassen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		width			Breite des Fensters!
/////////////////////////////////////////////////////////////////////////////
void CItemGSPage4::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_DESCRIPTION);
	CWnd* d2 = GetDlgItem(IDC_DESCRIPTION2);
	CWnd* d3 = GetDlgItem(IDC_DESCRIPTION3);
	ASSERT(d1 && d2 && d3);
	
	CRect pr;
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d1->MoveWindow(&pr);

	d2->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d2->MoveWindow(&pr);

	d3->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d3->MoveWindow(&pr);
}

BOOL CItemGSPage4::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	if (m_ps->m_pdoc->m_pRightView->m_pEditView->m_pSite) {
			m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
			CString txt;
			GetDlgItem(m_editid)->GetWindowText(txt);
			// Text des Feldes in CCEditView eintragen
			m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
	}
	if (m_ps->GetItem())
		EnableDialog(!m_ps->GetItem()->GetLink());
	else 
		EnableDialog(FALSE);

	GetDlgItem(IDC_KURZBESCHREIBUNG)->SetWindowText(
		Cpilotini::GetProjectProfileString("aliases",DN_BESCHR)
	);

	GetDlgItem(IDC_ERGAENZUNG1)->SetWindowText(
		Cpilotini::GetProjectProfileString("aliases",DN_ERGAENZ1)
	);
	GetDlgItem(IDC_ERGAENZUNG2)->SetWindowText(
		Cpilotini::GetProjectProfileString("aliases",DN_ERGAENZ2)
	);

	return status;
}

void CItemGSPage4::OnChange() 
{
	UpdateData();
	SetModified();
}

void CItemGSPage4::OnSetfocusDescription() 
{
	m_editid = IDC_DESCRIPTION;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
    GetDlgItem(IDC_E1)->ShowWindow(TRUE);
    GetDlgItem(IDC_E2)->ShowWindow(FALSE);
    GetDlgItem(IDC_E3)->ShowWindow(FALSE);
	// Text des Feldes in CCEditView eintragen
	m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
}

void CItemGSPage4::OnSetfocusDescription2() 
{
	m_editid = IDC_DESCRIPTION2;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
    GetDlgItem(IDC_E2)->ShowWindow(TRUE);
    GetDlgItem(IDC_E1)->ShowWindow(FALSE);
    GetDlgItem(IDC_E3)->ShowWindow(FALSE);
	// Text des Feldes in CCEditView eintragen
	m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
}

void CItemGSPage4::OnSetfocusDescription3() 
{
	m_editid = IDC_DESCRIPTION3;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
    GetDlgItem(IDC_E3)->ShowWindow(TRUE);
    GetDlgItem(IDC_E1)->ShowWindow(FALSE);
    GetDlgItem(IDC_E2)->ShowWindow(FALSE);
	// Text des Feldes in CCEditView eintragen
	m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
}


