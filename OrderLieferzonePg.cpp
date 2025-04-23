// OrderLieferzonePg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "catobj.h"
#include "OrderLieferzonePg.h"
#include "IstoolDoc.h"
#include "OrderLZDlg.h"
#include "OrderZAAusw.h"
#include ".\orderlieferzonepg.h"
#include "util.h"
#include "PreviewFileDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderLieferzonePg 


COrderLieferzonePg::COrderLieferzonePg(CIstoolDoc *p, CWnd* pParent /*=NULL*/)
	: CResizePropertyPage(COrderLieferzonePg::IDD)
{
	//{{AFX_DATA_INIT(COrderLieferzonePg)
	//}}AFX_DATA_INIT
	pdoc = p;
}


void COrderLieferzonePg::DoDataExchange(CDataExchange* pDX)
{
	CResizePropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COrderLieferzonePg)
	
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_LIST_ZAHLUNGSARTEN, m_ctrlList);

	//DDX_Control(pDX, IDC_ZAHLUNGSARTEN, m_lieferzonen);
}


BEGIN_MESSAGE_MAP(COrderLieferzonePg, CResizePropertyPage)
	//{{AFX_MSG_MAP(COrderLieferzonePg)
	ON_BN_CLICKED(IDC_BEARBEITEN, OnBearbeiten)
	ON_BN_CLICKED(IDC_NEU, OnNeu)
	ON_BN_CLICKED(IDC_LOESCHEN, OnLoeschen)
	ON_BN_CLICKED(IDC_ZAHLART, OnZahlart)
	ON_LBN_SELCHANGE(IDC_ZAHLUNGSARTEN, OnSelchangeZahlungsarten)
	ON_BN_CLICKED(IDC_GOAUF, OnGoauf)
	ON_BN_CLICKED(IDC_GOAB, OnGoab)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_GEWICHTSKLASSEN, OnBnClickedButtonGewichtsklassen)
//	ON_NOTIFY(HDN_ITEMCHANGED, 0, OnHdnItemchangedListZahlungsarten)
//	ON_NOTIFY(NM_RDBLCLK, IDC_LIST_ZAHLUNGSARTEN, OnNMRdblclkListZahlungsarten)
ON_NOTIFY(NM_DBLCLK, IDC_LIST_ZAHLUNGSARTEN, OnNMDblclkListZahlungsarten)
ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_ZAHLUNGSARTEN, OnLvnItemchangedListZahlungsarten)
ON_BN_CLICKED(IDC_IMPORT, OnBnClickedImport)
ON_NOTIFY(HDN_ITEMCLICK, 0, OnHdnItemclickListZahlungsarten)
END_MESSAGE_MAP()
 
/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderLieferzonePg 

void COrderLieferzonePg::OnBearbeiten() 
{
	COrderLZDlg dlg;
	if (index >= 0) {
		CLieferzone *auf = (CLieferzone *) m_ctrlList.GetItemData(index);
		dlg.m_kabsolut = auf->zuschlag;
		dlg.m_zkabsolut = auf->zkzuschlag;
		dlg.m_bezeichnung = auf->bezeichnung;
		dlg.m_anzeige = auf->anzeige;
		dlg.m_freeshipping = auf->enable_free_shipping;
		dlg.m_disable_freeshipping = auf->disable_free_shipping;

		if (IDOK == dlg.DoModal()) {
			auf->zuschlag = dlg.m_kabsolut;
			auf->zkzuschlag = dlg.m_zkabsolut;
			auf->bezeichnung = dlg.m_bezeichnung;
			auf->anzeige = dlg.m_anzeige;
			auf->enable_free_shipping = dlg.m_freeshipping;
			auf->disable_free_shipping = dlg.m_disable_freeshipping;

			FillListbox(index);
		}
	}
}

void COrderLieferzonePg::OnNeu() 
{
	COrderLZDlg dlg;

	if (IDOK == dlg.DoModal()) {
		CLieferzone *plz = new CLieferzone;
		InitLZ(plz,dlg.m_kabsolut,dlg.m_zkabsolut,dlg.m_bezeichnung,dlg.m_anzeige,-1);
		pdoc->myzonenlist.AddHead(plz);
		FillListbox(0);	
	}
}

void COrderLieferzonePg::InitLZ(CLieferzone *plz, COleCurrency lzzuschlag,COleCurrency zkzuschlag,
								CString bezeichnung, CString anzeige, int lzid) {
	int mylzid = 0;
	if (lzid == -1) {
		int maxid = 0;
		// höchste ID ermitteln
		POSITION p = pdoc->myzonenlist.GetHeadPosition();
		while (p) {
			CLieferzone *a = pdoc->myzonenlist.GetAt(p);
			if (a->ZonenId > maxid) {
				maxid = a->ZonenId;
			}
			pdoc->myzonenlist.GetNext(p);
		}
		mylzid = maxid + 1;
	} else {
		mylzid = lzid;
	}
	plz->ZonenId = mylzid;
	plz->zuschlag = lzzuschlag;
	plz->zkzuschlag = zkzuschlag;
	plz->bezeichnung = bezeichnung;
	plz->anzeige = anzeige;
}


void COrderLieferzonePg::OnLoeschen() 
{
	int nIndex = -1;
	int nDelItems = 0;
	int nSelItems = m_ctrlList.GetSelectedCount();
	CString msg("Die folgenden Lieferzonen werden gelöscht:\n");

	if (!nSelItems) return;

	// Ausgabe der zu löschen Lieferzonen
	POSITION pos = m_ctrlList.GetFirstSelectedItemPosition();
	while (pos) {

		// Nur 20 Einträge anzeigen. Danach Anzeige abschneiden.
		if ((nDelItems >= 20) && (nSelItems > nDelItems)) {
			CString msg2("");
			msg2.Format("\n\n+ %d weitere...", nSelItems - nDelItems);
			msg += msg2;
			break;
		}

		nIndex = m_ctrlList.GetNextSelectedItem(pos);
		CLieferzone *lz = (CLieferzone *) m_ctrlList.GetItemData(nIndex);

		CString msg2("");
		msg2.Format("\n- LZ - %d - %s - %s", lz->ZonenId, lz->bezeichnung, lz->anzeige);
		msg += msg2;

		nDelItems++;
	}

	// Lieferzonen löschen falls bestätigt
	if (AfxMessageBox(msg, MB_OKCANCEL) == IDOK) {
		while (pos = m_ctrlList.GetFirstSelectedItemPosition()) {
			nIndex = m_ctrlList.GetNextSelectedItem(pos);
			CLieferzone *lz = (CLieferzone *) m_ctrlList.GetItemData(nIndex);
			POSITION p = pdoc->myzonenlist.GetHeadPosition();
			while (p) {
				CLieferzone *l = pdoc->myzonenlist.GetAt(p);
				if (l==lz) {
					//in Aufschlägen löschen
					POSITION pa = pdoc->myaufschlaglist.GetHeadPosition();
					while (pa) {
						CAufschlag *a = pdoc->myaufschlaglist.GetAt(pa);
						int k = a->lieferzonen.GetUpperBound();
						int z =0;
						while ( z <= k) {
							if (l->ZonenId == a->lieferzonen[z]) {
								a->lieferzonen.RemoveAt(z);
								break;
							}
							++z;
						}
						pdoc->myaufschlaglist.GetNext(pa);
					}
					pdoc->myzonenlist.RemoveAt(p);
					delete l;
					break;
				}
				pdoc->myzonenlist.GetNext(p);
			}
			m_ctrlList.DeleteItem(nIndex);
		}
		OnSelchangeZahlungsarten();
	}
}


void COrderLieferzonePg::OnZahlart() 
{
	COrderZAAusw dlg;
	dlg.zahlarten = &(pdoc->myaufschlaglist);
	if (index >= 0) {
		CLieferzone *zone = (CLieferzone *) m_ctrlList.GetItemData(index);
		dlg.zone = zone;
		dlg.DoModal();
		FillListbox(index);
	}	

}

// Testen ob Zahlungsart (Aufschlag) noch in Benutzung ist
int COrderLieferzonePg::TestHaendlerAufschlag(int aid) {
	POSITION p = pdoc->myhaendlerlist.GetHeadPosition();
	while (p) {
		CHaendlerData *hd = pdoc->myhaendlerlist.GetAt(p);
		POSITION pa = hd->haendleraufschlag.GetHeadPosition();
		while (pa) {
			CHaendlerAufschlag *ha = hd->haendleraufschlag.GetAt(pa);
			if (ha->AufschlagId == aid) {
				AfxMessageBox("Zahlungsart wird noch bei mindestens einen Händler benutzt");
				return 0;
			}
			hd->haendleraufschlag.GetNext(pa);
		}
		pdoc->myhaendlerlist.GetNext(p);
	}
	return 1; // kann gelöscht werden
}


BOOL COrderLieferzonePg::OnInitDialog() 
{
	CResizePropertyPage::OnInitDialog();

	// Resize Verhalten der einzelnen Ctrls festlegen
	//#define SZ_RESIZE(x)		CRealRect(0,0,x,x) // resize 
	//#define SZ_REPOS(x)		CRealRect(x,x,x,x) // reposition 
	//#define SZ_HORRESIZE(x)	CRealRect(0,0,x,0) // horizontal resize
	//#define SZ_HORREPOS(x)	CRealRect(x,0,x,0) // horizontal reposition
	//#define SZ_VERRESIZE(x)	CRealRect(0,0,0,x) // vertical resize
	//#define SZ_VERREPOS(x)	CRealRect(0,x,0,x) // vertical reposition

	SetResize(IDC_BEARBEITEN, SZ_HORREPOS(1));
	SetResize(IDC_NEU, SZ_HORREPOS(1));
	SetResize(IDC_ZAHLART, SZ_HORREPOS(1));
	SetResize(IDC_BUTTON_GEWICHTSKLASSEN, SZ_HORREPOS(1));
	SetResize(IDC_IMPORT, SZ_HORREPOS(1));
	SetResize(IDC_LOESCHEN, SZ_HORREPOS(1));

	SetResize(IDC_GOAUF, SZ_VERREPOS(1));
	SetResize(IDC_GOAB, SZ_VERREPOS(1));

	SetResize(IDC_LIST_ZAHLUNGSARTEN, SZ_RESIZE(1));

	m_ctrlList.ModifyStyle(0, LVS_SHOWSELALWAYS);
	m_ctrlList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_FLATSB);
	m_ctrlList.InsertColumn(0, "ID", LVCFMT_LEFT, 25);
	m_ctrlList.InsertColumn(1, "Name", LVCFMT_LEFT, 80);
	m_ctrlList.InsertColumn(2, "Eigenschaften", LVCFMT_LEFT, 80);
	m_ctrlList.InsertColumn(3, "ZKZuschlag", LVCFMT_LEFT, 50);
	m_ctrlList.InsertColumn(4, "Versandkosten", LVCFMT_LEFT, 300);
	m_ctrlList.InsertColumn(5, "frei", LVCFMT_LEFT, 35);
	
	CLieferzone * auf;
	POSITION p = pdoc->myzonenlist.GetHeadPosition();
	int i = 0;
	while(p) {
		auf = pdoc->myzonenlist.GetAt(p);
		i = InsertLieferzone(auf, i);
		pdoc->myzonenlist.GetNext(p);
	}
	UpdateData(false);	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void COrderLieferzonePg::OnSelchangeZahlungsarten() 
{
	
}


void COrderLieferzonePg::OnOK() 
{
	UpdateData();
	CResizePropertyPage::OnOK();
}

void COrderLieferzonePg::OnGoauf() 
{
	int selindex = m_ctrlList.GetSelectionMark();
	if (selindex > 0) {
		CLieferzone *z =  (CLieferzone*) m_ctrlList.GetItemData(selindex);
		POSITION p = pdoc->myzonenlist.GetHeadPosition();
		POSITION prevpos = NULL;
		while (p) {
			CLieferzone *zip = pdoc->myzonenlist.GetAt(p);
			if (zip == z) {
				CLieferzone *zpip = pdoc->myzonenlist.GetAt(prevpos);
				pdoc->myzonenlist.SetAt(p,zpip);
				pdoc->myzonenlist.SetAt(prevpos,zip);
			}
			prevpos = p;
			zip->SetModified(); //alle verändert
			pdoc->myzonenlist.GetNext(p);
		}
		FillListbox(selindex - 1);
	}
}

void COrderLieferzonePg::OnGoab() 
{
	int selindex = m_ctrlList.GetSelectionMark();
	if ((selindex >= 0) && (selindex < m_ctrlList.GetItemCount() -1)) {
		CLieferzone *z =  (CLieferzone*) m_ctrlList.GetItemData(selindex);
		POSITION p = pdoc->myzonenlist.GetTailPosition();
		POSITION prevpos = NULL;
		while (p) {
			CLieferzone *zip = pdoc->myzonenlist.GetAt(p);
			if (zip == z) {
				CLieferzone *zpip = pdoc->myzonenlist.GetAt(prevpos);
				pdoc->myzonenlist.SetAt(p,zpip);
				pdoc->myzonenlist.SetAt(prevpos,zip);
			}
			zip->SetModified(); //alle verändert
			prevpos = p;
			pdoc->myzonenlist.GetPrev(p);
		}
		FillListbox(selindex + 1);
	}
}

void COrderLieferzonePg::FillListbox(int selItem)
{
    m_ctrlList.DeleteAllItems();
	CLieferzone * auf;
	POSITION p = pdoc->myzonenlist.GetHeadPosition();
	int i = 0;
	while(p) {
		auf = pdoc->myzonenlist.GetAt(p);
		i = InsertLieferzone(auf, i);
		pdoc->myzonenlist.GetNext(p);
	}
	if (selItem > -1) {
		if (selItem >= m_ctrlList.GetItemCount()) selItem = m_ctrlList.GetItemCount()-1;
		m_ctrlList.SetSelectionMark(selItem);
		m_ctrlList.SetItemState(selItem, LVIS_SELECTED, LVIS_SELECTED);
	}
	UpdateData(false);	
}

void COrderLieferzonePg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	index = m_ctrlList.GetSelectionMark();
	if (index >= 0) {
		 (CButton*)	GetDlgItem(IDC_GOAB)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_GOAUF)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_BEARBEITEN)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_ZAHLART)->EnableWindow(TRUE);
		 (CButton*) GetDlgItem(IDC_BUTTON_GEWICHTSKLASSEN)->EnableWindow(TRUE);
	} else {
		 (CButton*)	GetDlgItem(IDC_GOAB)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_GOAUF)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_BEARBEITEN)->EnableWindow(FALSE);
 		 (CButton*)	GetDlgItem(IDC_ZAHLART)->EnableWindow(FALSE);
		 (CButton*) GetDlgItem(IDC_BUTTON_GEWICHTSKLASSEN)->EnableWindow(FALSE);

	}
}

#include "ordergewichtsklassen.h"
void COrderLieferzonePg::OnBnClickedButtonGewichtsklassen()
{
	if (index >= 0) {
		CLieferzone *auf = (CLieferzone *) m_ctrlList.GetItemData(index);
		COrderGewichtsklassen dlg(auf);
		if (dlg.DoModal() == IDOK) pdoc->SetModifiedFlag();
		FillListbox(index);
	}
}

int COrderLieferzonePg::InsertLieferzone(CLieferzone* pauf, int index)
{
	VERIFY(pauf);
	//xxx
	if (index == -1) return -1;

	CString temp;
	temp.Format("%d", pauf->ZonenId);
	int i = m_ctrlList.InsertItem(index, temp, -1);
	m_ctrlList.SetItemText(i, 1, pauf->anzeige);
	m_ctrlList.SetItemText(i, 2, pauf->bezeichnung);
	temp = pauf->zkzuschlag.Format();	//XXX
	m_ctrlList.SetItemText(i, 3, temp);
    
	temp = "";
	CString temp2 = "";
	for (int counter = 0; counter < pauf->m_klassen.GetSize(); counter++) {
		temp2.Format("(%d: %d)", pauf->m_klassen[counter], pauf->m_zuschlaege[counter]);
		if (temp.GetLength())
			temp2 = "," + temp2;
		temp += temp2;
	}
	m_ctrlList.SetItemText(i, 4, temp);
	if (pauf->enable_free_shipping) {
		m_ctrlList.SetItemText(i, 5, "JA");
	} else {
		m_ctrlList.SetItemText(i, 5, "-");
	}

	m_ctrlList.SetItemData(i, (DWORD)pauf);

	return ++i;
}


void COrderLieferzonePg::OnNMDblclkListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult)
{
	CWnd* pwnd = GetDlgItem(IDC_BEARBEITEN);
	if (pwnd) {
		if (pwnd->IsWindowEnabled()) 
		{
			OnBearbeiten();
		}
	}
	*pResult = 0;
}

void COrderLieferzonePg::OnLvnItemchangedListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	index = pNMLV->iItem;
	if ((index >= 0) && (pNMLV->uNewState != 0)) {
		 (CButton*)	GetDlgItem(IDC_GOAB)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_GOAUF)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_BEARBEITEN)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_ZAHLART)->EnableWindow(TRUE);
		 (CButton*) GetDlgItem(IDC_BUTTON_GEWICHTSKLASSEN)->EnableWindow(TRUE);
	} else {
		 (CButton*)	GetDlgItem(IDC_GOAB)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_GOAUF)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_BEARBEITEN)->EnableWindow(FALSE);
 		 (CButton*)	GetDlgItem(IDC_ZAHLART)->EnableWindow(FALSE);
		 (CButton*) GetDlgItem(IDC_BUTTON_GEWICHTSKLASSEN)->EnableWindow(FALSE);
	}
	*pResult = 0;
}

#include "fileoverwritebox.h"
void COrderLieferzonePg::OnBnClickedImport()
{
	CString file;

	char *filter ="Lieferzonen Import (*.csv)|*.csv|Alle Dateien (*.*)|*.*||";
	CPreviewFileDlg fd(TRUE,NULL,NULL,
			OFN_HIDEREADONLY | OFN_PATHMUSTEXIST ,filter, IDD_FILEOPENPREVIEW1);

	fd.m_ofn.lpstrTitle = "Zonenliste importieren";
	if (pdoc)
		fd.m_ofn.lpstrInitialDir = pdoc->m_shop.m_Catalog;
	else
		fd.m_ofn.lpstrInitialDir = "C:\\";
	fd.m_ofn.lpstrFile = file.GetBuffer(_MAX_PATH);

	if (fd.DoModal() != IDOK) return;
	file = fd.GetPathName();

	if (file.IsEmpty()) return;
	try 
	{

		CStdioFile* fr = new CStdioFile(file,
										CFile::modeRead | CFile::typeText );
		CString l;
		int updatemode = 0;
		
		//Dateiaufbau
		//Kommentar ist #
		//<ID>;<Anzeigename>;<ZKZuschlag>;<start>;<betrag>;<start>;<betrag>;...
		//Beispiel (Betrag und Start ist in Cent)
		//23;Indien;India;2,0;0;1200;500;3300;1000;4500

		int line = 0;
		while (fr->ReadString(l)) {
			#define MAXSHIPPINGSTEPS 250
			//CString zonendef[MAXSHIPPINGSTEPS];
			int i = 0;
			int count = 0;
			BOOL error = FALSE;
			++line;
			CString linestr;
			linestr.Format("%d",line);
			if (!l.IsEmpty()) {
				if (l[0] != '#')  {
					
					CStringArray zonendef;
					int nItems = CUtil::split(";", l, &zonendef);

					if (nItems < 4) {
						// Zuwenig...
						continue;
					}

					// Gewichtsklassen als gültige Pärchen angegeben?
					if ((nItems - 4) % 2) {
						pdoc->m_shop.myMsgBox("Zeile "+ linestr +" in " + file + " fehlerhaft.\nAnzahl Klassen und Werte stimmt nicht überein", MB_OK);		
						continue;
					}
					
					// Entfernen leerer Gewichtsklassen (falls vorhanden)
					for (int j = 4; j < zonendef.GetCount()-1; j += 2) {
						if (!zonendef[j].GetLength()) {
							zonendef.RemoveAt(j, 2);
							j -= 2;
						}
					}

					// Klassen in korrekter Reihenfolge angegeben?
					for (int j = 6; j < zonendef.GetCount(); j += 2) {
						if (atoi(zonendef[j]) <= atoi(zonendef[j-2])) {
							pdoc->m_shop.myMsgBox("Zeile "+ linestr +" in " + file + " fehlerhaft.\nKlassen und Werte müssen aufsteigend sein", MB_OK);		
							error = TRUE;
							break;
						}
					}
					if (error) continue;

					// Mehr als MAXSHIPPINGSTEPS Gewichtsklassen?
					nItems = zonendef.GetCount();
					if (nItems - 4 > MAXSHIPPINGSTEPS) {
						CString err("");
						err.Format("Zuviele Gewichtsklassen.\nMöglich: %d, angegeben: %d", MAXSHIPPINGSTEPS, nItems - 4);
						pdoc->m_shop.myMsgBox("Zeile "+ linestr +" in " + file + " fehlerhaft.\n" + err, MB_OK);		
						continue;
					}
					
					CLieferzone *plz = NULL; // Wird gesetzt, falls Lieferzone aktualisiert werden soll.

					// auf eindeutige ID prüfen
					POSITION p = pdoc->myzonenlist.GetHeadPosition();
					while (p) {
						CLieferzone *a = pdoc->myzonenlist.GetAt(p);
						if (a->ZonenId == atoi(zonendef[0])) {
							if (!updatemode) {
								// Falls noch keine globale Einstellung getroffen: Dialog anzeigen
								CString msg("");
								msg.Format("Lieferzone %d - %s", a->ZonenId, a->bezeichnung);
								CFileOverwriteBox box("Lieferzone aktualisieren?", "Lieferzone existiert schon. Aktualisieren?", msg, &updatemode);
								box.DoModal();
							}

							if (updatemode == OVERWRITE_YES || updatemode == OVERWRITE_ALL) {
								// Vorhandene Lieferzone aktualisieren
								plz = a;
							} else {
								// Andernfalls abbrechen
								error = TRUE;
							}
							
							if (updatemode == OVERWRITE_YES || updatemode == OVERWRITE_NO) {
								// Nächstes Mal wieder fragen...
								updatemode = 0;
							}
							
							break;
						}
						pdoc->myzonenlist.GetNext(p);
					}

					// Alles ok? Dann Lieferzone eintragen
					if (!error) {
						if (!plz) {
							// Neue Lieferzone
							plz = new CLieferzone;
							pdoc->myzonenlist.AddTail(plz);
						} else {
							// Vorhandene Lieferzone wird aktualisiert.
							// Dazu müssen die vorhandenen Gewichtsklassen entfernt werden.
							// Alle anderen Werte werden in InitLZ neu gesetzt.
							plz->m_klassen.RemoveAll();
						}
						COleCurrency zkzuschlag,lzzuschlag;
						int lzid;
						lzid = atoi(zonendef[0]);
						zkzuschlag.ParseCurrency(zonendef[3]);
						lzzuschlag.ParseCurrency("0,0");
						InitLZ(plz,lzzuschlag,zkzuschlag,zonendef[1],zonendef[2],lzid);
						for (int i = 4; i < zonendef.GetCount() - 1; i += 2) {
							plz->AddKlasse(atoi(zonendef[i]),atoi(zonendef[i+1]));
						}
					}

				}
			}

		}
		fr->Close();
	}
	catch( CFileException* e )
	{
		e->ReportError();
	}
	FillListbox(0);	
}

static int CALLBACK MyCompareProc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	CLieferzone* plz1 = (CLieferzone*)lParam1;
	CLieferzone* plz2 = (CLieferzone*)lParam2;

	if (lParamSort == 0) {
		if (plz1->ZonenId < plz2->ZonenId) 
			return -1;
		else if (plz1->ZonenId > plz2->ZonenId) return 1;
		else return 0;
	} else if (lParamSort == 1) {
		return strcmp(plz1->bezeichnung, plz2->bezeichnung);
	} else if (lParamSort == 2) {
		return strcmp(plz1->anzeige, plz2->anzeige);
	} else if (lParamSort == 3) {
		if (plz1->zkzuschlag < plz2->zkzuschlag) 
			return -1;
		else if (plz1->zkzuschlag > plz2->zkzuschlag) return 1;
		else return 0;
	}
   return 0;
}

void COrderLieferzonePg::OnHdnItemclickListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMHEADER phdr = reinterpret_cast<LPNMHEADER>(pNMHDR);
	
	m_ctrlList.SortItems(MyCompareProc, phdr->iItem);

	*pResult = 0;
}
