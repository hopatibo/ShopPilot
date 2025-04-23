// WaehrungDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "Shop.h"
#include "WaehrungenDlg.h"
#include "WaehrungDlg.h"
#include "Util.h"
#include "htmlview.h"
#include ".\waehrungdlg.h"
#include "WaehrungXMLFactors.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CWaehrungDlg 
 
/* Wenn nur p_haupt übergeben wird, dann Hauptwährung bearbeiten */
CWaehrungDlg::CWaehrungDlg(CString strHaupt, CWaehrung *p_w, CWaehrungXMLFactors* pEZBfactors, CWnd* pParent /*=NULL*/)
	: CDialog(CWaehrungDlg::IDD, pParent)
	, m_strHaupt(_T(strHaupt))
{
	VERIFY(p_w);
	//{{AFX_DATA_INIT(CWaehrungDlg)
	m_wufaktor = 1.;
	m_wfreiformat = _T("");
	//}}AFX_DATA_INIT
	//p_shop = s;
	m_pWaehrung = p_w;

	// Wenn pEZBfactors==NULL ist, wird der Button zum Aktualisieren versteckt.
	m_pEZBfactors = pEZBfactors;
}


void CWaehrungDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWaehrungDlg)
	DDX_Control(pDX, IDC_WAEHRUNGSFORMATE, m_wformat);
	DDX_Text(pDX, IDC_WUFAKTOR, m_wufaktor);
	DDX_Text(pDX, IDC_WFREIFORMAT, m_wfreiformat);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_ALT, m_comboAlt);
	DDX_Text(pDX, IDC_EDIT_HAUPT, m_strHaupt);
}


BEGIN_MESSAGE_MAP(CWaehrungDlg, CDialog)
	//{{AFX_MSG_MAP(CWaehrungDlg)
	ON_CBN_SELCHANGE(IDC_WAEHRUNGSFORMATE, OnSelchangeWaehrungsformate)
	//}}AFX_MSG_MAP
	ON_CBN_SELCHANGE(IDC_ALT, OnCbnSelchangeAlt)
	ON_BN_CLICKED(IDC_BTN_LOADFACTOR, OnBnClickedBtnLoadfactor)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CWaehrungDlg 

BOOL CWaehrungDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// Online-Update erlauben?
	if (!m_pEZBfactors) { GetDlgItem(IDC_BTN_LOADFACTOR)->ShowWindow(SW_HIDE); }
	
	// Gültige Format-Strings erzeugen und in Combo-Box eintragen
	InitFormatstrings();

	// Gültige Währungsstrings einlesen
	m_comboAlt.AddString("(keine)");
	CStringList waehrungen;
	CWaehrung::getWaehrungen(&waehrungen);
	POSITION pos = waehrungen.GetHeadPosition();
	while (pos) {
		m_comboAlt.AddString(waehrungen.GetAt(pos));
		waehrungen.GetNext(pos);
	}

	// Aktuelle Alternativwährung selektieren
	if (LB_ERR == m_comboAlt.SelectString(-1, m_pWaehrung->aname)) {
		m_comboAlt.SelectString(-1, "(keine)");
	}

	// Faktor in Währungsobjekt gültig? Wenn 0, dann 1 eintragen
	m_pWaehrung->faktor ? m_wufaktor = m_pWaehrung->faktor : m_wufaktor = 1.;

	// Aktuelles Währungsformat selektieren
	m_wformat.SetCurSel(m_pWaehrung->formatid);

	// Freiformat eintragen
	m_wfreiformat = m_pWaehrung->freiformat;
	
	// Vorschaukomponente erzeugen
	m_pBrowser = new CHtmlEditCtrl;
	CRect r;
	GetDlgItem(IDC_DESCR)->GetWindowRect(&r);
	CRect rnew = CRect(r.left, r.bottom + 10, r.right, r.bottom + 75);
	ScreenToClient(&rnew);
	m_pBrowser->Create("", WS_VISIBLE | WS_CHILD, rnew, this, 1);
	m_pBrowser->EnableWindow(FALSE);
	m_pBrowser->SetDesignMode(1);

	UpdateData(0);

	// Vorschau und Beschreibungen aktualisieren
	OnSelchangeWaehrungsformate();
	return TRUE;

}

void CWaehrungDlg::OnOK() 
{
	UpdateData();

	// Faktor gültig?
	if (!((m_wufaktor >= 0.00000001) && (m_wufaktor <= 20000.))) {
		AfxMessageBox("Der Umrechnungsfaktor muss zwischen 0.00000001 und 20000 liegen.");
		return;
	}

	int sel = m_comboAlt.GetCurSel();
    CString newVal;
	m_comboAlt.GetLBText(sel, newVal);
	m_pWaehrung->aname = newVal;
	if (newVal == "(keine)") 
		m_pWaehrung->faktor = 1.;
	else 
		m_pWaehrung->faktor = m_wufaktor;
	m_pWaehrung->formatid = m_wformat.GetCurSel();
	if (m_wformat.GetCurSel() == 0) { 
		// Kein Format
		m_pWaehrung->format = ""; 
	}
	else if (m_wformat.GetCurSel() > 1) {
		// Alle gültigen, vorgegebenen Formate
		CString s;
		int pos = 0;
		m_wformat.GetLBText( m_wformat.GetCurSel(), s);
		s = CUtil::GetToken(s,"|", pos);
		s.TrimRight("\t ");
		m_pWaehrung->format = s;
	} else { 
		// Freies Format
		m_pWaehrung->format = "";
		m_pWaehrung->freiformat = m_wfreiformat; 
	}
	
	CDialog::OnOK();
}


void CWaehrungDlg::OnSelchangeWaehrungsformate() 
{
	int sel = m_wformat.GetCurSel();
	if (sel == 1)
		GetDlgItem(IDC_WFREIFORMAT)->EnableWindow(TRUE);
	else
		GetDlgItem(IDC_WFREIFORMAT)->EnableWindow(FALSE);

	// Formatbeschreibung ausgeben
	if (sel >= 0) GetDlgItem(IDC_DESCR)->SetWindowText(m_formatDescriptions[sel]);
	// Vorschau aktualisieren
	PrintSample();
}

void CWaehrungDlg::PrintSample(void)
{	
	UpdateData();
	
	CString h = this->m_strHaupt;
	int sel = m_comboAlt.GetCurSel();
	if (sel == -1) return;

    CString a;
	m_comboAlt.GetLBText(sel, a);
	CString html = "<html><head></head><body>";
	int formatsel = m_wformat.GetCurSel();

	switch (formatsel) {
	case 2: html += "1000,99 " + h; break; //2	h,h H
	case 3: html += h + " 1000,99"; break; //3	H h,h
	case 4: html += h + " 1.000,99"; break; //4	H h.h,h
	case 5: html += "1099,99 " + h + " 1589,67 " + a; break; //5	h,h H a,a A 
	case 6: html += h + " 1099,99 " + a + " 1589,67"; break; //6	H h,h A a,a
	case 7: html += "<b>1099,99 " + h + "</b><br>1589,67 " + a; break; //7	<B>h,h H</B><BR>a,a A
	case 8: html += "<b>" + h + " 1099,99 </b><br>" + a + " 1589,67"; break; //8	<B>H h,h</B><BR>A a,a
	case 9: html += "<b>" + h + " 1099,99 </b><br><small>" + a + " 1589,67</small>"; break; //9	<B>H h,h</B><BR><small>A a,a</small>
	case 10: html += "<b>1099,99 " + h + "</b><br><small>1589,67 " + a + "</small>"; break; //10	<B>h,h H</B><BR><small>a,a A</small>
	case 11: html += "<b>" + h + " 1.099,99 </b><br><small>" + a + " 1.589,67</small>"; break; //11	<B>H h.h,h</B><BR><small>A a.a,a</small>
	case 12: html += "<b>1.099,99 " + h + "</b><br><small>1.589,67 " + a + "</small>"; break; //12	<B>h.h,h H</B><BR><small>a.a,a A</small>
	case 13: html += "1000.99 " + a; break; //13	h.h H 
	case 14: html += a + " 1000.99"; break; //14	H h.h 
	case 15: html += a + " 1,000.99"; break; //15	H h,h.h
	case 16: html += "1099.99 " + a + " 1589.67 " + h; break; //16	h.h H a.a A
	case 17: html += a + " 1099.99 " + h + " 1589.67"; break; //17 17	H h.h A a.a
	case 18: html += "<b>1099.99 " + a + "</b><br>1589.67 " + h; break; //17	<B>h.h H</B><BR>a.a A
	case 19: html += "<b>" + a + " 1099.99</b><br>" + h + " 1589,67"; break; //<B>H h.h</B><BR>A a,a
	case 20: html += "<b>" + a + " 1099.99</b><br><small>" + h + " 1589.67</small>"; break; //19	<B>H h.h</B><BR><small>A a.a</small>
	case 21: html += "<b>1099.99 " + a + "</b><br><small>1589.67 " + h + "</small>"; break; //20	<B>h.h H</B><BR><small>a.a A</small>
	case 22: html += "<b>" + a + " 1,099.99</b><br><small>" + h + " 1,589.67</small>"; break; //21	<B>H h,h.h</B><BR><small>A a,a.a</small>
	case 23: html += "<b>1,099.99 " + a + "</b><br><small>1,589.67 " + h + "</small>"; break; //22	<B>h,h.h H</B><BR><small>a,a.a A</small>
	default: ;
	}

	html += "";

	html += "</body></html>";
	m_pBrowser->SetDocumentHTML(html);	
}

void CWaehrungDlg::InitFormatstrings(void)
{
	// Liste der Formate und der Beschreibungen anlegen
	m_formatDescriptions[0] = "kein Währungsformat";
	m_formatStrings[0] = "kein Währungsformat";
	m_formatDescriptions[1] = "Währungsformat frei definierbar";
	m_formatStrings[1] = "Währungsformat frei definierbar";
	m_formatDescriptions[2] = "Hauptwährung hinten";
	m_formatStrings[2] = "h,h H";
	m_formatDescriptions[3] = "Hauptwährung vorne";
	m_formatStrings[3] = "H h,h";
	m_formatDescriptions[4] = "Hauptwährung vorne, Tausendertrenner";
	m_formatStrings[4] = "H h.h,h";
	m_formatDescriptions[5] = "beide hinten";
	m_formatStrings[5] = "h,h H a,a A";
	m_formatDescriptions[6] = "beide vorne";
	m_formatStrings[6] = "H h,h A a,a";
	m_formatDescriptions[7] = "H fett, 2 Zeilen, v";
	m_formatStrings[7] = "<b>h,h H</b><br>a,a A";
	m_formatDescriptions[8] = "H fett, 2 Zeilen, h";
	m_formatStrings[8] = "<b>H h,h</b><br>A a,a";
	m_formatDescriptions[9] = "H fett A klein,2 Z, v";
	m_formatStrings[9] = "<b>H h,h</b><br><small>A a,a</small>";
	m_formatDescriptions[10] = "H fett A klein,2 Z, h";
	m_formatStrings[10] = "<b>h,h H</b><br><small>a,a A</small>";
	m_formatDescriptions[11] = "H fett A klein,2 Z, v";
	m_formatStrings[11] = "<b>H h.h,h</b><br><small>A a.a,a</small>";
	m_formatDescriptions[12] = "H fett A klein,2 Z, h";
	m_formatStrings[12] = "<b>h.h,h H</b><br><small>a.a,a A</small>";
	m_formatDescriptions[13] = "Alternativwährung hinten";
	m_formatStrings[13] = "a.a A";
	m_formatDescriptions[14] = "Alternativwährung vorne";
	m_formatStrings[14] = "A a.a";
	m_formatDescriptions[15] = "Alternativwährung vorne";
	m_formatStrings[15] = "A a,a.a";
	m_formatDescriptions[16] = "beide hinten";
	m_formatStrings[16] = "a.a A h.h H";
	m_formatDescriptions[17] = "beide vorne";
	m_formatStrings[17] = "A a.a H h.h";
	m_formatDescriptions[18] = "A fett, 2 Zeilen, v";
	m_formatStrings[18] = "<b>a.a A</b><br>h.h H";
	m_formatDescriptions[19] = "A fett, 2 Zeilen, h";
	m_formatStrings[19] = "<b>A a.a</b><br>H h,h";
	m_formatDescriptions[20] = "A fett H klein,2 Z, v";
	m_formatStrings[20] = "<b>A a.a</b><br><small>H h.h</small>";
	m_formatDescriptions[21] = "A fett H klein,2 Z, h";
	m_formatStrings[21] = "<b>a.a A</b><br><small>h.h H</small>";
	m_formatDescriptions[22] = "A fett H klein,2 Z, v";
	m_formatStrings[22] = "<b>A a,a.a</b><br><small>H h,h.h</small>";
	m_formatDescriptions[23] = "A fett H klein,2 Z, h";
	m_formatStrings[23] = "<b>a,a.a A</b><br><small>h,h.h H</small>";

	// Formate in Combobox eintragen
	m_wformat.Clear();
	for (int i = 0; i < 24; i++) {
		m_wformat.InsertString(i, m_formatStrings[i]);
	}
}

void CWaehrungDlg::OnCbnSelchangeAlt()
{
	PrintSample();
}

void CWaehrungDlg::OnBnClickedBtnLoadfactor()
{
	int sel = m_comboAlt.GetCurSel();
	if (sel == -1) return;
    CString curr;
	m_comboAlt.GetLBText(sel, curr);

	// Kurs der Hauptwährung auslesen
	double facHaupt = m_pEZBfactors->getFactor(CWaehrung::getStdCurrency(m_strHaupt));
	if (!facHaupt) {
		AfxMessageBox("Kurs der Währung " + m_strHaupt + " konnte nicht gelesen werden.");
		return;
	}
	// Kurs der Alternativwährung auslesen
	double facAlt   = m_pEZBfactors->getFactor(CWaehrung::getStdCurrency(curr));
	if (!facAlt) {
		AfxMessageBox("Kurs der Währung " + curr + " konnte nicht gelesen werden.");
		return;
	}

	// Kurs ausgeben
	m_wufaktor = facAlt / facHaupt;		
	UpdateData(0);
}
