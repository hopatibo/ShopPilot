#include "stdafx.h"
#include "ItemGSPage1.h"
#include "FileDialogs.h"
#include "Istool.h"
#include "ItemSheet.h"
#include "catobj.h"
#include "IstoolDoc.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "HTMLEditor/crtview.h"
#include <process.h>
#include "util.h"
#include "pilotini.h"
#include ".\itempage1.h"
#include ".\itemgspage1.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif


IMPLEMENT_DYNCREATE(CItemGSPage1, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CItemGSPage1
CItemGSPage1::CItemGSPage1() : CPropertyPageExt(CItemGSPage1::IDD)
, m_is_percent(FALSE)
, m_min_order_value(COleCurrency(0, 0))
, m_is_limited(FALSE)
, m_gs_count(0)
, m_is_interval(FALSE)
, m_startguelt(0)
, m_endguelt(0)
, m_is_autocart(FALSE)
, m_productvisiable(FALSE)
, m_combineable(FALSE)
{
	//{{AFX_DATA_INIT(CItemGSPage1)
	//}}AFX_DATA_INIT
	m_editid = IDC_DESCRIPTION;
	SetModified(FALSE);
}

CItemGSPage1::~CItemGSPage1()
{
}


void CItemGSPage1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemGSPageOld1)
	DDX_ArtikelID(pDX, IDC_IDNR, m_idnr);
	DDV_MaxChars(pDX, m_idnr, 40);
	DDX_Preisangabe(pDX, IDC_PRICE, m_price);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_ISPERCENT, m_is_percent);
	DDX_Text(pDX, IDC_PRICE2, m_min_order_value);
	DDX_Check(pDX, IDC_IS_LIMITED, m_is_limited);
	DDX_Text(pDX, IDC_GS_COUNT, m_gs_count);
	DDX_Check(pDX, IDC_IS_INTERVAL, m_is_interval);
	DDX_DateTimeCtrl(pDX, IDC_STARTGUELT, m_startguelt);
	DDX_DateTimeCtrl(pDX, IDC_ENDEGUELT, m_endguelt);
	DDX_Check(pDX, IDC_IS_AUTOCART, m_is_autocart);
	DDX_Check(pDX, IDC_PRODUCTVISIABLE, m_productvisiable);
	DDX_Control(pDX, IDC_STEUERSATZ, m_steuersatz);
	DDX_Check(pDX, IDC_IS_COMBINEABLE, m_combineable);
}


BEGIN_MESSAGE_MAP(CItemGSPage1, CPropertyPage)
	//{{AFX_MSG_MAP(CItemGSPage1)
	ON_EN_CHANGE(IDC_IDNR, OnChange)
	ON_EN_CHANGE(IDC_PRICE, OnChange)
	ON_EN_CHANGE(IDC_ISPERCENT, OnChange)
	ON_EN_CHANGE(IDC_PRICE2, OnChange)
	ON_EN_CHANGE(IDC_STARTGUELT, OnChange)
	ON_EN_CHANGE(IDC_ENDEGUELT, OnChange)
	ON_EN_CHANGE(IDC_IS_AUTOCART, OnChange)
	ON_EN_CHANGE(IDC_PRODUCTVISIABLE, OnChange)
	ON_EN_CHANGE(IDC_IS_COMBINEABLE, OnChange)
	//}}AFX_MSG_MAP
	ON_CBN_EDITUPDATE(IDC_STEUERSATZ, OnChange)
	ON_CBN_SELENDOK(IDC_STEUERSATZ, OnCbnSelendokSteuersatz)
	ON_BN_CLICKED(IDC_IS_LIMITED, OnChange)
	ON_BN_CLICKED(IDC_IS_INTERVAL, OnChange)
	ON_BN_CLICKED(IDC_IS_COMBINEABLE, OnChange)
END_MESSAGE_MAP()




BOOL CItemGSPage1::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	// Gutschein Prefix abscheiden

	BuilSteuersatzCombo();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

/////////////////////////////////////////////////////////////////////////////
//	Felder (de)aktivieren
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		show			Aktivieren wenn true, sonst deaktivieren
/////////////////////////////////////////////////////////////////////////////
void CItemGSPage1::EnableDialog(BOOL show) {
	if (!show) {
        GetDlgItem(IDC_IDNR)->EnableWindow(false);
		GetDlgItem(IDC_PRICE)->EnableWindow(false);
	} 	else  {
        GetDlgItem(IDC_IDNR)->EnableWindow(true);
		GetDlgItem(IDC_PRICE)->EnableWindow(true);
	}
	CWnd* pwnd = GetDlgItem(IDC_STEUERSATZ);
	if (pwnd != NULL) ((CComboBox*)pwnd)->SetCurSel(selectedSteuersatz);
}


/////////////////////////////////////////////////////////////////////////////
//	Ctrls in der Breite anpassen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		width			Breite des Fensters!
/////////////////////////////////////////////////////////////////////////////
void CItemGSPage1::ResizeCtrls(int width,int height)
{
}

BOOL CItemGSPage1::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	if (m_ps->GetItem()) {
		EnableDialog(!m_ps->GetItem()->GetLink());
		((CWnd*) GetDlgItem(IDC_GSPREFIX))->SetWindowText(CItem::VoucherPrefix);
		Show_and_Hide();
	}
	else 
		EnableDialog(FALSE);
	return status;
}

void CItemGSPage1::OnChange() 
{
	UpdateData();
	Show_and_Hide();
	SetModified();
}

void CItemGSPage1::Show_and_Hide() {
	if (m_is_limited)
        GetDlgItem(IDC_GS_COUNT)->EnableWindow(true);
	else 
        GetDlgItem(IDC_GS_COUNT)->EnableWindow(false);

	if (m_is_interval) {
        GetDlgItem(IDC_STARTGUELT)->EnableWindow(true);
        GetDlgItem(IDC_ENDEGUELT)->EnableWindow(true);
	}else{ 
        GetDlgItem(IDC_STARTGUELT)->EnableWindow(false);
        GetDlgItem(IDC_ENDEGUELT)->EnableWindow(false);
	}
//	UpdateData(false);
}

void CItemGSPage1::BuilSteuersatzCombo() {
	CString str;
	int index;

	m_steuersatz.ResetContent();

	str.Format("%4.1f%%",pISTOOLDOC->m_shop.GetSteuersatzWert(0));
	index = m_steuersatz.AddString(str);

	str.Format("%4.1f%%",pISTOOLDOC->m_shop.GetSteuersatzWert(1));
	index = m_steuersatz.AddString(str);

	str.Format("%4.1f%%",pISTOOLDOC->m_shop.GetSteuersatzWert(2));
	index = m_steuersatz.AddString(str);
}

void CItemGSPage1::OnCbnSelendokSteuersatz()
{
	selectedSteuersatz = ((CComboBox*)GetDlgItem(IDC_STEUERSATZ))->GetCurSel();
	SetModified();
	UpdateData(true);
}


