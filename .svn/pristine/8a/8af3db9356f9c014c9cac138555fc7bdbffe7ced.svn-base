#include "stdafx.h"
#include "ItemGSPage2.h"
#include "Istool.h"
#include "ItemSheet.h"
#include "catobj.h"
#include "IstoolDoc.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "HTMLEditor/crtview.h"
#include "FileDialogs.h"
#include <process.h>
#include "util.h"
#include "pilotini.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CItemGSPage2, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CItemGSPage2
CItemGSPage2::CItemGSPage2() : CPropertyPageExt(CItemGSPage2::IDD)
{
	//{{AFX_DATA_INIT(CItemGSPage2)
	m_detailtext = _T("");
	m_dpicture = _T("");
	m_template = _T("");
	//}}AFX_DATA_INIT
	m_editid = IDC_DETAILTEXT;
}

CItemGSPage2::~CItemGSPage2()
{
}

void CItemGSPage2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemGSPage2)
	DDX_Text(pDX, IDC_DETAILTEXT, m_detailtext);
	DDX_Text(pDX, IDC_PICTURE, m_dpicture);
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CItemGSPage2, CPropertyPage)
	//{{AFX_MSG_MAP(CItemGSPage2)
	ON_BN_CLICKED(IDC_BILD_AUSW, OnBildAusw)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(IDC_EDITICON, OnEditicon)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	ON_EN_CHANGE(IDC_PICTURE, OnChange)
	ON_EN_CHANGE(IDC_TEMPLATE, OnChange)
	ON_EN_CHANGE(IDC_DETAILTEXT, OnChange)
	ON_EN_SETFOCUS(IDC_DETAILTEXT,OnSetfocusDetailtext)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


void CItemGSPage2::OnBildAusw() {
	UpdateData(true);
	CString test = m_dpicture;
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_dpicture);
	UpdateData(false);
	if (test != m_dpicture) OnChange();
}

BOOL CItemGSPage2::OnInitDialog() 
{
	UpdateData(false);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CItemGSPage2::EnableDialog(BOOL show) {
	if (!show) {
		GetDlgItem(IDC_PICTURE)->EnableWindow(false);
		GetDlgItem(IDC_EDITICON)->EnableWindow(false);
		GetDlgItem(IDC_BILD_AUSW)->EnableWindow(false);
		GetDlgItem(IDC_TEMPLATE)->EnableWindow(false);
		GetDlgItem(IDC_EDITVORLAGE)->EnableWindow(false);
		GetDlgItem(IDC_VORL_AUSW)->EnableWindow(false);
		GetDlgItem(IDC_DETAILTEXT)->EnableWindow(false);
	} else {
		GetDlgItem(IDC_PICTURE)->EnableWindow(true);
		GetDlgItem(IDC_EDITICON)->EnableWindow(true);
		GetDlgItem(IDC_BILD_AUSW)->EnableWindow(true);
		GetDlgItem(IDC_TEMPLATE)->EnableWindow(true);
		GetDlgItem(IDC_EDITVORLAGE)->EnableWindow(true);
		GetDlgItem(IDC_VORL_AUSW)->EnableWindow(true);
		GetDlgItem(IDC_DETAILTEXT)->EnableWindow(true);
	}
}

void CItemGSPage2::OnVorlAusw() 
{
	UpdateData(true);
	CString test = m_template;
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
	if (test != m_template) OnChange();
}

void CItemGSPage2::OnEditicon() 
{	CString p,a;
	UpdateData(true);
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_dpicture);
		
}


void CItemGSPage2::OnEditvorlage() 
{
	CString p,a,sp;
	UpdateData(true);
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}

/////////////////////////////////////////////////////////////////////////////
//	Ctrls in der Breite anpassen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		width			Breite des Fensters!
/////////////////////////////////////////////////////////////////////////////
void CItemGSPage2::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_DETAILTEXT);
	
	ASSERT(d1);
	
	CRect pr;
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d1->MoveWindow(&pr);
}

BOOL CItemGSPage2::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
//	m_ps->m_pdoc->m_pRightView->m_pArtikelView->ResizeNow();	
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

	return status;
}

void CItemGSPage2::OnChange() 
{
	UpdateData();
	SetModified();
}


void CItemGSPage2::OnSetfocusDetailtext() {
	m_editid = IDC_DETAILTEXT;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
	// Text des Feldes in CCEditView eintragen
	m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
}