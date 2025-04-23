#include "stdafx.h"
/*#include "ItemGSPage1.h"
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
#include ".\itemgbpage1.h"
#include "utilvoucher.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif


IMPLEMENT_DYNCREATE(CItemGBPage1, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CItemGSPage1
CItemGBPage1::CItemGBPage1() : CPropertyPageExt(CItemGBPage1::IDD)
, m_is_percent(FALSE)
, m_min_order_value(COleCurrency(0, 0))
, m_gs_count(0)
, m_is_interval(FALSE)
, m_startguelt(0)
, m_endguelt(0)
, m_combineable(FALSE)
{
	//{{AFX_DATA_INIT(CItemGBPage1)
	//}}AFX_DATA_INIT
	m_bGenerated = FALSE;
	m_editid = IDC_DESCRIPTION;
	SetModified(FALSE);
}

CItemGBPage1::~CItemGBPage1()
{
}


void CItemGBPage1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemGBPage1)
	DDX_ArtikelID(pDX, IDC_IDNR, m_idnr);
	DDV_MaxChars(pDX, m_idnr, 40);
	DDX_Preisangabe(pDX, IDC_PRICE, m_price);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_ISPERCENT, m_is_percent);
	DDX_Text(pDX, IDC_PRICE2, m_min_order_value);
	//DDX_Check(pDX, IDC_IS_LIMITED, m_is_limited);
	DDX_Text(pDX, IDC_GS_COUNT, m_gs_count);
	DDX_Check(pDX, IDC_IS_INTERVAL, m_is_interval);
	DDX_DateTimeCtrl(pDX, IDC_STARTGUELT, m_startguelt);
	DDX_DateTimeCtrl(pDX, IDC_ENDEGUELT, m_endguelt);
	//DDX_Check(pDX, IDC_IS_AUTOCART, m_is_autocart);
	//DDX_Check(pDX, IDC_PRODUCTVISIABLE, m_productvisiable);
}


BEGIN_MESSAGE_MAP(CItemGBPage1, CPropertyPage)
	//{{AFX_MSG_MAP(CItemGBPage1)
	ON_EN_CHANGE(IDC_IDNR, OnChange)
	ON_EN_CHANGE(IDC_PRICE, OnChange)
	ON_EN_CHANGE(IDC_ISPERCENT, OnChange)
	ON_EN_CHANGE(IDC_PRICE2, OnChange)
	ON_EN_CHANGE(IDC_STARTGUELT, OnChange)
	ON_EN_CHANGE(IDC_ENDEGUELT, OnChange)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_IS_INTERVAL, OnChange)
	ON_BN_CLICKED(IDC_BTN_GENERATE, OnBnClickedBtnGenerate)
END_MESSAGE_MAP()




BOOL CItemGBPage1::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	// Gutschein Prefix abscheiden

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

/////////////////////////////////////////////////////////////////////////////
//	Felder (de)aktivieren
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		show			Aktivieren wenn true, sonst deaktivieren
/////////////////////////////////////////////////////////////////////////////
void CItemGBPage1::EnableDialog(BOOL show) {
	GetDlgItem(IDC_IDNR)->EnableWindow(show && !m_bGenerated);
	GetDlgItem(IDC_PRICE)->EnableWindow(show);
}


/////////////////////////////////////////////////////////////////////////////
//	Ctrls in der Breite anpassen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		width			Breite des Fensters!
/////////////////////////////////////////////////////////////////////////////
void CItemGBPage1::ResizeCtrls(int width,int height)
{
}

BOOL CItemGBPage1::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	if (m_ps->GetItem()) {
		EnableDialog(!m_ps->GetItem()->GetLink());
		((CWnd*) GetDlgItem(IDC_GSPREFIX))->SetWindowText(CItem::MultiVoucherPrefix);
		Show_and_Hide();
	}
	else 
		EnableDialog(FALSE);
	return status;
}

void CItemGBPage1::OnChange() 
{
	UpdateData();
	Show_and_Hide();
	SetModified();
}

void CItemGBPage1::Show_and_Hide() {
	//GetDlgItem(IDC_GS_COUNT)->EnableWindow(true);
	
	if (m_is_interval) {
        GetDlgItem(IDC_STARTGUELT)->EnableWindow(true);
        GetDlgItem(IDC_ENDEGUELT)->EnableWindow(true);
	}else{ 
        GetDlgItem(IDC_STARTGUELT)->EnableWindow(false);
        GetDlgItem(IDC_ENDEGUELT)->EnableWindow(false);
	}

	GetDlgItem(IDC_BTN_GENERATE)->EnableWindow(!m_bGenerated);
	GetDlgItem(IDC_IDNR)->EnableWindow(!m_bGenerated);
	GetDlgItem(IDC_GS_COUNT)->EnableWindow(!m_bGenerated);
	GetDlgItem(IDC_STATIC_HINT_GENERATED)->ShowWindow(m_bGenerated ? SW_SHOW : SW_HIDE);
//	UpdateData(false);
}


void CItemGBPage1::OnBnClickedBtnGenerate()
{
	UpdateData();
	ASSERT(!m_bGenerated);

	if (m_gs_count <= 0) {
		AfxMessageBox("Ungültige Anzahl. Gutscheinliste wird nicht erzeugt.");
		return;
	}

	//AfxMessageBox("generating...");

	// Dateiauswahl
	char *filter ="Textdatei (*.txt)|*.txt||";

	CFileDialog fd(FALSE,"txt", pISTOOLDOC->m_shop.m_Catalog + "\\" + CItem::MultiVoucherPrefix + m_idnr + ".txt",
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,filter);
	if (fd.DoModal() != IDOK) return;

	//AfxMessageBox(fd.GetPathName());
	//return;

	CStdioFile f;
	if (!f.Open(fd.GetPathName(), CFile::modeCreate | CFile::modeWrite)) {
		AfxMessageBox("Datei konnte nicht angelegt werden.\nGutscheinliste wird nicht erzeugt.");
		return;
	}

	CStringArray vouchers;
	CUtilVoucher utilvoucher(CItem::MultiVoucherPrefix, m_idnr, NULL);
	utilvoucher.generateVouchers(m_gs_count, vouchers);

	for (int i = 0; i < vouchers.GetCount(); i++) {
		f.WriteString(vouchers[i] + "\n");
	}

	f.Close();

	m_ps->setGBGenerated();
	m_bGenerated = TRUE;
	Show_and_Hide();
}
*/