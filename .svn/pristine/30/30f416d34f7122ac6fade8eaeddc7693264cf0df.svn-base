// FindReplacePrices.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "FindReplacePrices.h"
#include "istooldoc.h"
#include ".\findreplaceprices.h"


// CFindReplacePrices-Dialogfeld

IMPLEMENT_DYNAMIC(CFindReplacePrices, CDialog)
CFindReplacePrices::CFindReplacePrices(CItemList* pItems,
									 bool bAllItems, CIstoolDoc* pDoc,
									 CWnd* pParent /*=NULL*/)
	: CDialog(CFindReplacePrices::IDD, pParent)
	, m_dExtraCharge(1)
	, m_dFactor(0)
	, m_iSelection(0)
{
	m_pItems = pItems;
	m_iSelection = bAllItems;
	m_pDoc = pDoc;
}

CFindReplacePrices::~CFindReplacePrices()
{
}

void CFindReplacePrices::DoDataExchange(CDataExchange* pDX)
{
	CString t = "";
	GetDlgItem(IDC_EDIT_EXTRACHARGE)->GetWindowText(t);
	t.Replace('.',',');
	GetDlgItem(IDC_EDIT_EXTRACHARGE)->SetWindowText(t);
	GetDlgItem(IDC_EDIT_FACTOR)->GetWindowText(t);
	t.Replace('.',',');
	GetDlgItem(IDC_EDIT_FACTOR)->SetWindowText(t);

	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_SOURCE, m_ctrlSource);
	DDX_Control(pDX, IDC_COMBO_TARGET, m_ctrlTarget);
	DDX_Text(pDX, IDC_EDIT_EXTRACHARGE, m_dExtraCharge);
	DDX_Text(pDX, IDC_EDIT_FACTOR, m_dFactor);
	DDX_Control(pDX, IDC_COMBO_STEUERSATZ, m_ctrlSteuersatz);
	DDX_Radio(pDX, IDC_RADIO_SELECTION, m_iSelection);
}


BEGIN_MESSAGE_MAP(CFindReplacePrices, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CFindReplacePrices-Meldungshandler

void CFindReplacePrices::OnBnClickedOk()
{
	Replace();
	OnOK();
}

BOOL CFindReplacePrices::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_dExtraCharge = 0;
	m_dFactor = 1.0;

	// Quell- und Ziel-Combos füllen
	int iIndex = 0;
	POSITION pos = m_pDoc->mysubcatalogs.GetHeadPosition();
	while (pos) {
		CSubCatalog *pSC = m_pDoc->mysubcatalogs.GetAt(pos);
		CString str = "";
		str.Format("%d - %s (%s)", pSC->subcatid, pSC->name, pSC->langname);
		m_ctrlSource.InsertString(iIndex, str);
		m_ctrlTarget.InsertString(iIndex, str);
		m_ctrlSource.SetItemData(iIndex, (DWORD)pos);
		m_ctrlTarget.SetItemData(iIndex, (DWORD)pos);
		iIndex++;
		m_pDoc->mysubcatalogs.GetNext(pos);
	}
	m_ctrlSource.InsertString(0, "Hauptkatalog");
	m_ctrlSource.SetItemData(0, 0);
	m_ctrlSource.SetCurSel(0);
	m_ctrlTarget.InsertString(0, "Hauptkatalog");
	m_ctrlTarget.SetItemData(0, 0);
	m_ctrlTarget.SetCurSel(0);


	// Steuersatz-Combo füllen und mit (alle) vorbelegen
	for (iIndex = 0; iIndex < 3; iIndex++) {
		CString str = "";
		str.Format("%4.1f%%",m_pDoc->m_shop.GetSteuersatzWert(iIndex));
		m_ctrlSteuersatz.InsertString(iIndex, str);
	}
	m_ctrlSteuersatz.InsertString(3, "(alle)");
	m_ctrlSteuersatz.SetCurSel(3);

	/* Ersetzen in: Wenn keine Auswahl vorhanden, diese Option sperren */
	if (!m_pItems->GetCount()) {
		CWnd* pwnd = GetDlgItem(IDC_RADIO_SELECTION);
		pwnd->EnableWindow(0);
		m_iSelection = 1;
	}

	UpdateData(0);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

int CFindReplacePrices::Replace(void)
{
	UpdateData();

	int iCount = 0;
	int iCountItemPrices = 0;
	int iCountVariantPrices = 0;
	int iCountItemPrices_err = 0;
	int iCountVariantPrices_err = 0;
	
	if (0 != m_iSelection) { /* in alle */	
		// Alle gemerketen Artikel löschen und auf komplette Artikelliste verpointern
		m_pItems->RemoveAll();
		m_pItems = &m_pDoc->myitems;
	}

	POSITION pos = m_pItems->GetHeadPosition();
	while (pos) {
		CItem* it = m_pItems->GetAt(pos);

		// Prices speichert die Preise des Quellartikels
		// Das erste Element ist immer der Preis des Hauptartikel (HA) / des Subkatalog-Artikels (SKA)
		// Alle Elemente danach sind die Preise der Varianten (HA / SCA)
		CStringList prices;

		int iVariantCount = 0;
		int iSteuerindex = m_ctrlSteuersatz.GetCurSel();
		// Nur Artikel mit passendem Steuersatz anfassen
			// alle					// passender Steuersatz
		if ((iSteuerindex == 3) || (it->GetSteuersatz() == iSteuerindex)) {
			if (m_ctrlSource.GetCurSel() > 0) {
				// Quelle: Subkatalog
				// Zuerst Hauptartikelpreis
				CItemEx *pTempS = it->itemexroot;
				CSubCatalog* pSubcat = NULL;
				{
					POSITION pos = (POSITION) m_ctrlSource.GetItemData(m_ctrlSource.GetCurSel());
					if (pos) {
						pSubcat = m_pDoc->mysubcatalogs.GetAt(pos);		
					}
				}
				if (!pSubcat) return 0;

				do {
					// Passenden Subkat finden
					if (pTempS->subcatid == pSubcat->subcatid) {
						if (pTempS->modified) {
							prices.AddTail(pTempS->Price);
						} else {
							prices.AddTail(it->GetPrice());
						}
						//bFoundSource = TRUE;
						break;
					}
					pTempS = pTempS->next;
				} while (pTempS != it->itemexroot);

				// Dann Varianten (falls vorhanden)
				CSubItem *pVariant = it->GetSubItem();
				if (pVariant) {
					// Artikel hat Varianten
					CSubItem *pTempVariant = pVariant;
					do {
						iVariantCount++;

						// passenden Subkat der aktuellen Variante suchen
						CSubItemEx *pTempVariantSubkat = pTempVariant->subitemexroot;
						do {
							if (pTempVariantSubkat->subcatid == pSubcat->subcatid) {
								if (pTempS->modified) {
									prices.AddTail(pTempVariantSubkat->GetPrice());
								} else {
									prices.AddTail(pTempVariant->GetPrice());
								}
								//bFoundSource = TRUE;
								break;
							}
							pTempVariantSubkat = pTempVariantSubkat->GetNext();
						} while (pTempVariantSubkat);
						
						pTempVariant = pTempVariant->GetNext();
					} while (pTempVariant);	
				}
			} else {
				// Quelle: Hauptkatalog
				CSubItem *pVariant = it->GetSubItem();
				prices.AddTail(it->GetPrice());
				if (pVariant) {
					// Artikel hat Varianten
					CSubItem *pTempVariant = pVariant;
					do {
						iVariantCount++;
						prices.AddTail(pTempVariant->GetPrice());
						pTempVariant = pTempVariant->GetNext();
					} while (pTempVariant);
				}
			}

			// Preise modifizieren
			{
				int iIndex = 0;
				int i;
				POSITION pos = prices.GetHeadPosition();
				while (pos) {
					CString price = prices.GetAt(pos);

					// Gültige Zahl?
					BOOL bNum = TRUE;
					for (i = 0; i < price.GetLength(); i++) {
						if (!isdigit(price[i])) {
							if (!((price[i] == ',') || (price[i] == '.')) ) {
								bNum = FALSE;
								break;
							}
						}
					}

					if (bNum) {
						price.Replace('.',',');
						double dPrice = atof(price);
						dPrice = dPrice * m_dFactor + m_dExtraCharge;
						price.Format("%.2f", dPrice);
						if (iIndex == 0) { iCountItemPrices++; }
						else { iCountVariantPrices++; }
					} else {
						CString what = "Artikelpreis";
						if (iIndex == 0) { iCountItemPrices_err++; }
						else { 
							iCountVariantPrices_err++; 
							what = "Variantenpreis";
						}
						AfxMessageBox("Artikel: " + (CString)it->GetIdNr() + "\n" + what + ": " +
							price + " kann nicht angepasst werden!\nPreis wird unverändert übernommen.");
					}

					prices.SetAt(pos, price);
					prices.GetNext(pos);
					i++;
				}
			}

			if (m_ctrlTarget.GetCurSel() > 0) {
				// Ziel: Subkatalog
				// Zuerst Hauptartikelpreis
				CItemEx *pTempS = it->itemexroot;
				CSubCatalog* pSubcat = NULL;
				{
					POSITION pos = (POSITION) m_ctrlTarget.GetItemData(m_ctrlTarget.GetCurSel());
					if (pos) {
						pSubcat = m_pDoc->mysubcatalogs.GetAt(pos);		
					}
				}

				if (pSubcat) {
					do {
						// Passenden Subkat finden und Preis des Subkatartikels eintragen
						if (pos) {
							if (pTempS->subcatid == pSubcat->subcatid) {
								pTempS->Price = prices.RemoveHead();
								break;
							}
						}
						pTempS = pTempS->next;
					} while ((pTempS != it->itemexroot) && pTempS);

					// Dann Varianten (falls vorhanden)
					CSubItem *pVariant = it->GetSubItem();
					if (pVariant) {
						// Artikel hat Varianten
						CSubItem *pTempVariant = pVariant;
						do {
							iVariantCount++;

							// passenden Subkat der aktuellen Variante suchen und die jew. Preise eintragen
							CSubItemEx *pTempVariantSubkat = pTempVariant->subitemexroot;
							do {
								if (pTempVariantSubkat->subcatid == pSubcat->subcatid) {
									pTempVariantSubkat->SetPrice(prices.RemoveHead());
									break;
								}
								pTempVariantSubkat = pTempVariantSubkat->GetNext();
							} while (pTempVariantSubkat);
							
							pTempVariant = pTempVariant->GetNext();
						} while (pTempVariant);	
					}
				}
			} else {
				// Ziel: Hauptkatalog
				CSubItem *pVariant = it->GetSubItem();
				it->setPrice(prices.RemoveHead());
				if (pVariant) {
					// Artikel hat Varianten
					CSubItem *pTempVariant = pVariant;
					do {
						//iVariantCount++;
						//prices.AddTail(pTempVariant->GetPrice());
						pTempVariant->SetPrice(prices.RemoveHead());
						pTempVariant = pTempVariant->GetNext();
					} while (pTempVariant);
				}
			}
			iCount++;
		}

		m_pItems->GetNext(pos);
	}

	CString output = "";
	CString tmp = "";
	tmp.Format("Verarbeitete Artikel:\t%d\n", iCount);	output += tmp;
	tmp.Format("Angepasste Artikelpreise:\t%d ok, %d Fehler\n", iCountItemPrices, iCountItemPrices_err);	output += tmp;
	tmp.Format("Angepasste Variantenpreise:\t%d ok, %d Fehler", iCountVariantPrices, iCountVariantPrices_err);	output += tmp;
	AfxMessageBox(output, MB_ICONINFORMATION);

	return iCount;
}
