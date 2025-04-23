#include "stdafx.h"
#include "istool.h"
#include "waehrungdlg.h"
#include "waehrungendlg.h"
#include "shop.h"
#include "WaehrungXMLFactors.h"

IMPLEMENT_DYNAMIC(CWaehrungenDlg, CDialog)
CWaehrungenDlg::CWaehrungenDlg(CShop* pShop, CWnd* pParent /*=NULL*/)
	: CDialog(CWaehrungenDlg::IDD, pParent)
	, m_strHaupt(_T(pShop->HauptWaehrung))
	, m_bAutoupdate(FALSE)
{
	VERIFY(pShop);
	if (m_strHaupt == "&euro;") {
		m_strHaupt = "€";
	}
	if (m_strHaupt == "&pound;") {
		m_strHaupt = "£";
	}
	m_pShop = pShop;

	// Objekt zur Onlineaktualisierung
	m_pEZBFactors = new CWaehrungXMLFactors;
}

CWaehrungenDlg::~CWaehrungenDlg()
{
	delete m_pEZBFactors;
}

void CWaehrungenDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_ALTERNATIVES, m_alternatives);
	DDX_Control(pDX, IDC_HAUPT, m_comboHaupt);
	DDX_CBString(pDX, IDC_HAUPT, m_strHaupt);
	DDX_Check(pDX, IDC_CHECK_AUTOUPDATE, m_bAutoupdate);
}

BEGIN_MESSAGE_MAP(CWaehrungenDlg, CDialog)
	//{{AFX_MSG_MAP(CWaehrungenDlg)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_BEARBEITEN, OnBearbeiten)
	ON_BN_CLICKED(IDC_NEU, OnNeu)
	ON_BN_CLICKED(IDC_LOESCHEN, OnLoeschen)
	ON_LBN_SELCHANGE(IDC_LIST_ALTERNATIVES, OnSelchangeWaehrungen)
	ON_BN_CLICKED(IDC_GOAUF, OnGoauf)
	ON_BN_CLICKED(IDC_GOAB, OnGoab)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
	
	//ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_ZAHLUNGSARTEN, OnLvnItemchangedListZahlungsarten)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_ALTERNATIVES, OnLvnItemchangedListAlternatives)
	ON_BN_CLICKED(IDAENDERN, OnBnClickedIDAendern)
	ON_CBN_SELCHANGE(IDC_HAUPT, OnCbnSelchangeHaupt)
	ON_BN_CLICKED(IDC_BTN_UPDATEFACTORS, OnBnClickedBtnUpdatefactors)
END_MESSAGE_MAP()



// CWaehrungenDlg-Meldungshandler

BOOL CWaehrungenDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_alternatives.ModifyStyle(0, LVS_SHOWSELALWAYS);
	m_alternatives.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_FLATSB);
	m_alternatives.InsertColumn(0, "ID", LVCFMT_LEFT, 25);
	m_alternatives.InsertColumn(1, "Hauptwährung", LVCFMT_LEFT, 50);
	m_alternatives.InsertColumn(2, "Alternativwährung", LVCFMT_LEFT, 50);
	m_alternatives.InsertColumn(3, "Umrechnungsfaktor", LVCFMT_LEFT, 80);
	m_alternatives.InsertColumn(4, "Ausgabeformat", LVCFMT_LEFT, 100);

	// Gültige Währungsstrings einlesen
	CStringList waehrungen;
	CWaehrung::getWaehrungen(&waehrungen);
	POSITION pos = waehrungen.GetHeadPosition();
	while (pos) {
		m_comboHaupt.AddString(waehrungen.GetAt(pos));
		waehrungen.GetNext(pos);
	}

	// Hauptwährung selektieren
	if (LB_ERR == m_comboHaupt.SelectString(-1, m_strHaupt)) {
		m_comboHaupt.InsertString(m_comboHaupt.GetCount(), m_strHaupt);
        m_comboHaupt.SelectString(-1, m_strHaupt);
	}

	m_bAutoupdate = m_pShop->m_bAutoUpdateCurrencys;

	// Währungen eintragen
	FillListbox(-1);
	
	return TRUE;  
}
 
/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderLieferzonePg 

void CWaehrungenDlg::OnBearbeiten() 
{
	UpdateData();
	CWaehrung *pw_h = (CWaehrung*) m_alternatives.GetItemData(index);
	
	CWaehrungDlg dlg(m_strHaupt, pw_h, m_pEZBFactors);	
	
	if (IDOK == dlg.DoModal()) {
		FillListbox(index);
	}
}

void CWaehrungenDlg::OnNeu() 
{
	CWaehrung* pw = new CWaehrung;
	CWaehrungDlg dlg(m_strHaupt, pw, m_pEZBFactors);
	if (dlg.DoModal() == IDOK) {
		// MAXID+1 bestimmen
		unsigned int max = 0;
		POSITION pos = m_pShop->m_waehrungen.GetHeadPosition();
		while (pos) {
			CWaehrung* p = m_pShop->m_waehrungen.GetAt(pos);
			if (p->id > max) max = p->id;
			m_pShop->m_waehrungen.GetNext(pos);
		}
		max++;
		pw->id = max;

		m_pShop->m_waehrungen.AddTail(pw);
		int newIndex = m_alternatives.GetItemCount();
		InsertWaehrung(pw, newIndex);
		m_alternatives.SetSelectionMark(newIndex);
		m_alternatives.SetItemState(newIndex, LVIS_SELECTED, LVIS_SELECTED);
	} else { delete pw; }
}

void CWaehrungenDlg::OnSelchangeWaehrungen() {

}

void CWaehrungenDlg::OnLoeschen() 
{
	if (index > 0) {
		CWaehrung *pw = (CWaehrung*) m_alternatives.GetItemData(index);
		POSITION p = m_pShop->m_waehrungen.GetHeadPosition();
		while (p) {
			CWaehrung *w = m_pShop->m_waehrungen.GetAt(p);
			if (w==pw) {
				m_pShop->m_waehrungen.RemoveAt(p);
				delete w;
				break;
			}
			m_pShop->m_waehrungen.GetNext(p);
		}
		FillListbox(index);
	}
	RedrawWindow();
}

void CWaehrungenDlg::OnGoauf() 
{
	int selindex = m_alternatives.GetSelectionMark();
	if (selindex > 1) {
		CWaehrung *z =  (CWaehrung*) m_alternatives.GetItemData(selindex);
		POSITION p = m_pShop->m_waehrungen.GetHeadPosition();
		POSITION prevpos = NULL;
		while (p) {
			CWaehrung *zip = m_pShop->m_waehrungen.GetAt(p);
			if (zip == z) {
				CWaehrung *zpip = m_pShop->m_waehrungen.GetAt(prevpos);
				m_pShop->m_waehrungen.SetAt(p,zpip);
				m_pShop->m_waehrungen.SetAt(prevpos,zip);
			}
			prevpos = p;
			m_pShop->m_waehrungen.GetNext(p);
		}
		FillListbox(selindex - 1);
	}
}

void CWaehrungenDlg::OnGoab() 
{
	int selindex = m_alternatives.GetSelectionMark();
	if ((selindex > 0) && (selindex < m_alternatives.GetItemCount() -1)) {
		CWaehrung *z =  (CWaehrung*) m_alternatives.GetItemData(selindex);
		POSITION p = m_pShop->m_waehrungen.GetTailPosition();
		POSITION prevpos = NULL;
		while (p) {
			CWaehrung *zip = m_pShop->m_waehrungen.GetAt(p);
			if (zip == z) {
				CWaehrung *zpip = m_pShop->m_waehrungen.GetAt(prevpos);
				m_pShop->m_waehrungen.SetAt(p,zpip);
				m_pShop->m_waehrungen.SetAt(prevpos,zip);
			}
			prevpos = p;
			m_pShop->m_waehrungen.GetPrev(p);
		}
		FillListbox(selindex + 1);
	}
}

void CWaehrungenDlg::FillListbox(int selItem)
{
    m_alternatives.DeleteAllItems();
	CWaehrung * pw;
	POSITION p = m_pShop->m_waehrungen.GetHeadPosition();
	int i = 0;
	while(p) {
		pw = m_pShop->m_waehrungen.GetAt(p);
		i = InsertWaehrung(pw, i);
		m_pShop->m_waehrungen.GetNext(p);
	}
	if (selItem >= m_alternatives.GetItemCount()) selItem = m_alternatives.GetItemCount()-1;
	m_alternatives.SetSelectionMark(selItem);
	m_alternatives.SetItemState(selItem, LVIS_SELECTED, LVIS_SELECTED);
	UpdateData(false);	
}

void CWaehrungenDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	//index = m_alternatives.GetSelectionMark();
	if (index >= 0) {
		if (index != 0) {
			(CButton*) GetDlgItem(IDC_GOAB)->EnableWindow(TRUE);
			(CButton*) GetDlgItem(IDC_GOAUF)->EnableWindow(TRUE);
			(CButton*) GetDlgItem(IDC_LOESCHEN)->EnableWindow(TRUE);
			(CButton*) GetDlgItem(IDAENDERN)->EnableWindow(TRUE);
		} else {
			(CButton*) GetDlgItem(IDC_GOAB)->EnableWindow(FALSE);
			(CButton*) GetDlgItem(IDC_GOAUF)->EnableWindow(FALSE);
			(CButton*) GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
			(CButton*) GetDlgItem(IDAENDERN)->EnableWindow(FALSE);
		}
		(CButton*) GetDlgItem(IDC_BEARBEITEN)->EnableWindow(TRUE);
	} else {
		 (CButton*)	GetDlgItem(IDC_GOAB)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_GOAUF)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_BEARBEITEN)->EnableWindow(FALSE);
		 (CButton*) GetDlgItem(IDAENDERN)->EnableWindow(FALSE);
	}
}

int CWaehrungenDlg::InsertWaehrung(CWaehrung* pw, int index)
{
	CString id; 
	id.Format("%d", pw->id);

	int i = m_alternatives.InsertItem(index, id);
	m_alternatives.SetItemText(i, 1, m_strHaupt);
	m_alternatives.SetItemText(i, 2, pw->aname);
	CString strFaktor; strFaktor.Format("%f", pw->faktor);
	m_alternatives.SetItemText(i, 3, strFaktor);
	CString format = pw->format;
	if (pw->formatid == 1) format = pw->freiformat;
	m_alternatives.SetItemText(i, 4, format);
	m_alternatives.SetItemData(i, (DWORD)pw);

	return ++i;
}

void CWaehrungenDlg::OnBnClickedOk()
{
	UpdateData();
	m_strHaupt.Replace("€","&euro;");
	m_strHaupt.Replace("£","&pound;");
	m_pShop->HauptWaehrung = m_strHaupt;
	m_pShop->m_bAutoUpdateCurrencys = m_bAutoupdate;
	OnOK();
}

void CWaehrungenDlg::OnLvnItemchangedListAlternatives(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	index = pNMLV->iItem;
	if ((index >= 0) && (pNMLV->uNewState != 0)) {
		if (index != 0) {
			(CButton*) GetDlgItem(IDC_GOAB)->EnableWindow(TRUE);
			(CButton*) GetDlgItem(IDC_GOAUF)->EnableWindow(TRUE);
			(CButton*) GetDlgItem(IDC_LOESCHEN)->EnableWindow(TRUE);
			(CButton*) GetDlgItem(IDAENDERN)->EnableWindow(TRUE);
		} else {
			(CButton*) GetDlgItem(IDC_GOAB)->EnableWindow(FALSE);
			(CButton*) GetDlgItem(IDC_GOAUF)->EnableWindow(FALSE);
			(CButton*) GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
			(CButton*) GetDlgItem(IDAENDERN)->EnableWindow(FALSE);
		}
		(CButton*) GetDlgItem(IDC_BEARBEITEN)->EnableWindow(TRUE);
	} else {
		 (CButton*)	GetDlgItem(IDC_GOAB)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_GOAUF)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_BEARBEITEN)->EnableWindow(FALSE);
		 (CButton*) GetDlgItem(IDAENDERN)->EnableWindow(FALSE);
	}
	*pResult = 0;
}

#include "waehrungiddlg.h"
#include ".\waehrungendlg.h"
void CWaehrungenDlg::OnBnClickedIDAendern()
{
	CWaehrung* pw = (CWaehrung*) m_alternatives.GetItemData(index);
	int id = pw->id;

	CWaehrungIDDlg dlg(id, &m_pShop->m_waehrungen);
	if (dlg.DoModal() == IDOK) { 
		pw->id = dlg.m_id; 
		FillListbox(index);
	}
}

void CWaehrungenDlg::OnCbnSelchangeHaupt()
{
	UpdateData();
	FillListbox(index);
}

void CWaehrungenDlg::OnBnClickedBtnUpdatefactors()
{
	UpdateData();
	if (CWaehrung::UpdateAllCurrencysToEZB(m_strHaupt, &m_pShop->m_waehrungen, true))
		FillListbox(index);
}
