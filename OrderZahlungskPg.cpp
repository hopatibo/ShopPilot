// OrderZahlungskPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "shop.h"
#include "catobj.h"
#include "OrderZahlungskPg.h"
#include "IstoolDoc.h"
#include "OrderLZAusw.h"
#include "OrderZKDlg.h"
#include "OrderZkId.h"
#include "OrderPayPal.h"
#include "OrderSUEW.h"
#include ".\orderzahlungskpg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderZahlungskPg 


COrderZahlungskPg::COrderZahlungskPg(CIstoolDoc *p, CWnd* pParent /*=NULL*/)
	: CResizePropertyPage(COrderZahlungskPg::IDD)
{
	//{{AFX_DATA_INIT(COrderZahlungskPg)
	//}}AFX_DATA_INIT
	pdoc = p;
}


void COrderZahlungskPg::DoDataExchange(CDataExchange* pDX)
{
	//DDX_Control(pDX, IDC_ZAHLUNGSARTEN, m_zahlungsarten);
	CResizePropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COrderZahlungskPg)
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_LIST_ZAHLUNGSARTEN, m_ctrlList);
}


BEGIN_MESSAGE_MAP(COrderZahlungskPg, CResizePropertyPage)
	//{{AFX_MSG_MAP(COrderZahlungskPg)
	ON_BN_CLICKED(IDC_BEARBEITEN, OnBearbeiten)
	ON_BN_CLICKED(IDC_NEU, OnNeu)
	ON_BN_CLICKED(IDC_LOESCHEN, OnLoeschen)
	ON_LBN_SELCHANGE(IDC_LIST_ZAHLUNGSARTEN, OnSelchangeZahlungsarten)
	ON_BN_CLICKED(IDC_GOAUF, OnGoauf)
	ON_BN_CLICKED(IDC_GOAB, OnGoab)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_LIEFERZONE, OnLieferzone)
	ON_BN_CLICKED(IDAENDERN, OnAendern)
	ON_LBN_DBLCLK(IDC_ZAHLUNGSARTEN, OnDblclkZahlungsarten)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_LANGUAGE, OnBnClickedLanguage)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_ZAHLUNGSARTEN, OnLvnItemchangedListZahlungsarten)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_ZAHLUNGSARTEN, OnNMDblclkListZahlungsarten)
	ON_BN_CLICKED(IDC_PAYPAL, OnBnClickedPaypal)
	ON_BN_CLICKED(IDC_SUEW, OnBnClickedSuew)
END_MESSAGE_MAP()
 
/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderZahlungskPg 

void COrderZahlungskPg::OnBearbeiten() 
{
	COrderZKDlg dlg;
	if (index >= 0) {
		CAufschlag *auf = (CAufschlag *) m_ctrlList.GetItemData(index);
		dlg.m_VorlagenVerz = pdoc->m_shop.m_Catalog;
		dlg.m_kabsolut = auf->preis;
		dlg.m_kprozentual = auf->prozentualekosten;
		dlg.m_ktext = auf->bezeichnung;
		dlg.m_zakommentar = auf->zakommentar;
		dlg.m_template = auf->bestform.GetFilename();
		dlg.m_mailvorlage = auf->mailvorlage.GetFilename();
		dlg.m_zszuordnung = auf->zscode;
		dlg.m_kabsbis = auf->preisbis;
		if (IDOK == dlg.DoModal()) {
			auf->Setpreis(dlg.m_kabsolut);
			auf->Setprozentualekosten(dlg.m_kprozentual);
			auf->Setbezeichnung(dlg.m_ktext);
			auf->Setzakommentar(dlg.m_zakommentar);
			auf->Setbestform(dlg.m_template); 
			auf->Setmailvorlage(dlg.m_mailvorlage);
			auf->Setzscode(dlg.m_zszuordnung);
			auf->Setpreisbis(dlg.m_kabsbis);
			
			FillListbox(index);
		}
	}
}




void COrderZahlungskPg::OnNeu() 
{
	COrderZKDlg dlg;
	CAufschlag *auf = new CAufschlag;

	dlg.m_VorlagenVerz = pdoc->m_shop.m_Catalog;
	dlg.m_kabsolut.SetCurrency(0,0);
	dlg.m_kabsbis.SetCurrency(0,0);
	dlg.m_kprozentual = 0.0;
	dlg.m_ktext = "";
	dlg.m_zakommentar = "";
	if (IDOK == dlg.DoModal()) {
		CAufschlag *auf = new CAufschlag;
		// höchste ID ermitteln
		int maxid = 0;
		POSITION p = pdoc->myaufschlaglist.GetHeadPosition();
		while (p) {
			CAufschlag *a = pdoc->myaufschlaglist.GetAt(p);
			if (a->AufschlagId > maxid) {
				maxid = a->AufschlagId;
			}
			pdoc->myaufschlaglist.GetNext(p);
		}
		while (auf->zahlungsparameter.GetSize() < 10) {
			auf->zahlungsparameter.Add("");
		}
		auf->AufschlagId = maxid + 1;
		auf->Setpreis(dlg.m_kabsolut);
		auf->Setprozentualekosten(dlg.m_kprozentual);
		auf->Setbezeichnung(dlg.m_ktext);
		auf->Setzakommentar(dlg.m_zakommentar);
		auf->Setbestform(dlg.m_template); 
		auf->Setmailvorlage(dlg.m_mailvorlage);
		auf->Setzscode(dlg.m_zszuordnung);
		auf->Setpreisbis(dlg.m_kabsbis);
		pdoc->myaufschlaglist.AddHead(auf);
		FillListbox(0);	
	}
}

void COrderZahlungskPg::OnLoeschen() 
{
	if (index >= 0) {
		CAufschlag *auf = (CAufschlag *) m_ctrlList.GetItemData(index);
		POSITION p = pdoc->myaufschlaglist.GetHeadPosition();
		while (p) {
			CAufschlag *a = pdoc->myaufschlaglist.GetAt(p);
			if (a==auf) {
				if (TestHaendlerAufschlag(a->AufschlagId)) {
					pdoc->myaufschlaglist.RemoveAt(p);
					delete a;
					break;
				} else 
					return;
			}
			pdoc->myaufschlaglist.GetNext(p);
		}
		m_ctrlList.DeleteItem(index);
	}
	OnSelchangeZahlungsarten();
}

// Testen ob Zahlungsart (Aufschlag) noch in Benutzung ist
int COrderZahlungskPg::TestHaendlerAufschlag(int aid) {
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


BOOL COrderZahlungskPg::OnInitDialog() 
{
	CResizePropertyPage::OnInitDialog();

	// Resize Verhalten der einzelnen Ctrls festlegen
	//#define SZ_RESIZE(x)		CRealRect(0,0,x,x) // resize 
	//#define SZ_REPOS(x)		CRealRect(x,x,x,x) // reposition 
	//#define SZ_HORRESIZE(x)	CRealRect(0,0,x,0) // horizontal resize
	//#define SZ_HORREPOS(x)	CRealRect(x,0,x,0) // horizontal reposition
	//#define SZ_VERRESIZE(x)	CRealRect(0,0,0,x) // vertical resize
	//#define SZ_VERREPOS(x)	CRealRect(0,x,0,x) // vertical reposition

	// Multiline
	SetResize(IDC_BEARBEITEN, SZ_HORREPOS(1));
	SetResize(IDC_NEU, SZ_HORREPOS(1));
	SetResize(IDAENDERN, SZ_HORREPOS(1));
	SetResize(IDC_LIEFERZONE, SZ_HORREPOS(1));
	SetResize(IDC_LANGUAGE, SZ_HORREPOS(1));
	SetResize(IDC_PAYPAL, SZ_HORREPOS(1));
	SetResize(IDC_SUEW, SZ_HORREPOS(1));

	SetResize(IDC_LOESCHEN, SZ_VERREPOS(1));
	SetResize(IDC_GOAUF, SZ_VERREPOS(1));
	SetResize(IDC_GOAB, SZ_VERREPOS(1));

	SetResize(IDC_LIST_ZAHLUNGSARTEN, SZ_RESIZE(1));





	m_ctrlList.ModifyStyle(0, LVS_SHOWSELALWAYS);
	m_ctrlList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_FLATSB);
	m_ctrlList.InsertColumn(0, "ID", LVCFMT_LEFT, 40);
	m_ctrlList.InsertColumn(1, "Bezeichnung", LVCFMT_LEFT, 90);
	m_ctrlList.InsertColumn(2, "Kommentar", LVCFMT_LEFT, 90);
	m_ctrlList.InsertColumn(3, "Lieferz.", LVCFMT_LEFT, 90);
	m_ctrlList.InsertColumn(4, "Sprache", LVCFMT_LEFT, 90);

	CAufschlag * auf;

	POSITION p = pdoc->myaufschlaglist.GetHeadPosition();
	int i = 0;
	while(p) {
		auf = pdoc->myaufschlaglist.GetAt(p);
		i = InsertAufschlag(auf, i);
		pdoc->myaufschlaglist.GetNext(p);
	}
	UpdateData(false);	
	return TRUE;  
}

CString COrderZahlungskPg::GetText(CAufschlag * auf) {
	ASSERT(0);
	CString text;
	text.Format("%d %s (",auf->AufschlagId,auf->bezeichnung);
	int k = auf->lieferzonen.GetUpperBound();
	for (int z = 0; z <= k; ++z) {
		POSITION p = pdoc->myzonenlist.GetHeadPosition();
		while (p) {
			CLieferzone *pz = pdoc->myzonenlist.GetAt(p);
			if (auf->lieferzonen[z] == pz->ZonenId) {
				text += pz->bezeichnung ;
				pdoc->myzonenlist.GetNext(p);
				if (p) text+= ", ";
			} else {
				pdoc->myzonenlist.GetNext(p);
			}
		}
	}
	return text + ")";
}

void COrderZahlungskPg::OnSelchangeZahlungsarten() 
{
	
}


void COrderZahlungskPg::OnOK() 
{
	UpdateData();
	CResizePropertyPage::OnOK();
}

void COrderZahlungskPg::OnGoauf() 
{
	int selindex = m_ctrlList.GetSelectionMark();
	if (selindex > 0) {
		CAufschlag *z =  (CAufschlag*) m_ctrlList.GetItemData(selindex);
		POSITION p = pdoc->myaufschlaglist.GetHeadPosition();
		POSITION prevpos = NULL;
		while (p) {
			CAufschlag *zip = pdoc->myaufschlaglist.GetAt(p);
			if (zip == z) {
				CAufschlag *zpip = pdoc->myaufschlaglist.GetAt(prevpos);
				pdoc->myaufschlaglist.SetAt(p,zpip);
				pdoc->myaufschlaglist.SetAt(prevpos,zip);
			}
			prevpos = p;
			zip->SetModified(); //alle verändert
			pdoc->myaufschlaglist.GetNext(p);
		}
		FillListbox(selindex - 1);
	}
}

void COrderZahlungskPg::OnGoab() 
{
	int selindex = m_ctrlList.GetSelectionMark();
	if ((selindex >= 0) && (selindex < m_ctrlList.GetItemCount() -1)) {
		CAufschlag *z =  (CAufschlag*) m_ctrlList.GetItemData(selindex);
		POSITION p = pdoc->myaufschlaglist.GetTailPosition();
		POSITION prevpos = NULL;
		while (p) {
			CAufschlag *zip = pdoc->myaufschlaglist.GetAt(p);
			if (zip == z) {
				CAufschlag *zpip = pdoc->myaufschlaglist.GetAt(prevpos);
				pdoc->myaufschlaglist.SetAt(p,zpip);
				pdoc->myaufschlaglist.SetAt(prevpos,zip);
			}
			zip->SetModified(); //alle verändert
			prevpos = p;
			pdoc->myaufschlaglist.GetPrev(p);
		}
		FillListbox(selindex + 1);
	}
}

void COrderZahlungskPg::FillListbox(int selItem)
{
    m_ctrlList.DeleteAllItems();
	CAufschlag * auf;
	POSITION p = pdoc->myaufschlaglist.GetHeadPosition();
	int i = 0;
	while(p) {
		auf = pdoc->myaufschlaglist.GetAt(p);
		i = InsertAufschlag(auf, i);
		pdoc->myaufschlaglist.GetNext(p);
	}
	m_ctrlList.SetSelectionMark(selItem);
	m_ctrlList.SetItemState(selItem, LVIS_SELECTED, LVIS_SELECTED);
}

void COrderZahlungskPg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	index = m_ctrlList.GetSelectionMark();
	if (index >= 0) {
		 (CButton*)	GetDlgItem(IDC_GOAB)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_GOAUF)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_BEARBEITEN)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_LIEFERZONE)->EnableWindow(TRUE);
	} else {
		 (CButton*)	GetDlgItem(IDC_GOAB)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_GOAUF)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_BEARBEITEN)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_LIEFERZONE)->EnableWindow(FALSE);
	}
}



void COrderZahlungskPg::OnLieferzone() 
{
	COrderLZAusw dlg;
	dlg.zones = &(pdoc->myzonenlist);
	if (index >= 0) {
		CAufschlag *auf = (CAufschlag *) m_ctrlList.GetItemData(index);
		dlg.auf = auf;
		dlg.DoModal();
		FillListbox(index);
	}	
}

void COrderZahlungskPg::OnAendern() 
{
	COrderZkId dlg;	

	if (index >= 0) {
		CAufschlag *auf = (CAufschlag *) m_ctrlList.GetItemData(index);
		dlg.m_id = auf->AufschlagId;
		if (IDOK==dlg.DoModal()) {
			BOOL found = FALSE;
			POSITION p = pdoc->myaufschlaglist.GetHeadPosition();
			while(p) {
				CAufschlag *test = pdoc->myaufschlaglist.GetAt(p);
				if (test->AufschlagId == dlg.m_id) found = TRUE;
				pdoc->myaufschlaglist.GetNext(p);
			}
			// nur falls nicht vorhanden
			if (!found) {
				auf->SetAufschlagId(dlg.m_id);
				FillListbox(0);
			}
		}
	}
}

void COrderZahlungskPg::OnDblclkZahlungsarten() 
{
	
	
}

#include "LanguageSelectionDlg.h"
void COrderZahlungskPg::OnBnClickedLanguage()
{
	if (index < 0) return;
	CAufschlag *auf = (CAufschlag *) m_ctrlList.GetItemData(index);
	CLanguageSelectionDlg sdlg(pdoc, auf->language);
	if (sdlg.DoModal() == IDOK) {
		auf->language = sdlg.m_iLang;
		auf->SetModified();
		FillListbox(index);
	}
}

int COrderZahlungskPg::InsertAufschlag(CAufschlag* pauf, int index)
{
	VERIFY(pauf);
	//xxx
	if (index == -1) return -1;

	CString temp;
	temp.Format("%d", pauf->AufschlagId);
	int i = m_ctrlList.InsertItem(index, temp, -1);
	m_ctrlList.SetItemText(i, 1, pauf->bezeichnung);
	m_ctrlList.SetItemText(i, 2, pauf->zakommentar); //Kommentar

	temp = "";

	for (int i2 = 0; i2 < pauf->lieferzonen.GetCount(); i2++) {
		POSITION p = pdoc->myzonenlist.GetHeadPosition();
		while (p) {
			CLieferzone *pz = pdoc->myzonenlist.GetAt(p);
			if (pauf->lieferzonen[i2] == pz->ZonenId) {
				if (temp.IsEmpty())
					temp = pz->bezeichnung;
				else 
					temp += ", " + pz->bezeichnung;
			}
			pdoc->myzonenlist.GetNext(p);
		}	
	}
	m_ctrlList.SetItemText(i, 3, temp);


	CString lname[MAXLANG+2];
	lname[0] = "universell";
	pISTOOLDOC->m_shop.getLanglist(&lname[1]);
	temp = lname[pauf->language + 1];

	/*CString lname[MAXLANG];
	
	m_ctrlCombo.AddString("universell");
	m_ctrlCombo.SetItemData(0, -1);

	// Sprachen auslesen und in Combo einfügen
	for (int i=0; i < MAXLANG; i++) {
		CString str;
		str.Format("lang%d", i+1);
		lname[i] = AfxGetApp()->GetProfileString("language",str);
		if (!lname[i].IsEmpty()) {
			int index = m_ctrlCombo.AddString(lname[i]);
			m_ctrlCombo.SetItemData(index, i);
		}
	}

	m_ctrlCombo.SetCurSel(m_iLang + 1);*/
	m_ctrlList.SetItemText(i, 4, temp);

	m_ctrlList.SetItemData(i, (DWORD)pauf);

	return ++i;
}

void COrderZahlungskPg::OnLvnItemchangedListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	
	index = pNMLV->iItem;
	if ((index >= 0) && (pNMLV->uNewState != 0)) {
		 CAufschlag* pauf = (CAufschlag*) m_ctrlList.GetItemData(index);
		 if (pauf->zscode == PAYPALMUTIACCOUNT) {
			(CButton*)	GetDlgItem(IDC_PAYPAL)->EnableWindow(TRUE);
		 } else {
			(CButton*)	GetDlgItem(IDC_PAYPAL)->EnableWindow(FALSE);
		 }
	  	 (CButton*)	GetDlgItem(IDC_GOAB)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_GOAUF)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_BEARBEITEN)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_LIEFERZONE)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDAENDERN)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_LANGUAGE)->EnableWindow(TRUE);
		 if (pauf->zscode == ZS_SOFORTUEBW) {
			 (CButton*)	GetDlgItem(IDC_SUEW)->EnableWindow(TRUE);
		 } else {
			 (CButton*)	GetDlgItem(IDC_SUEW)->EnableWindow(FALSE);
		 }

	} else {
		 (CButton*)	GetDlgItem(IDC_GOAB)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_GOAUF)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_BEARBEITEN)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_LIEFERZONE)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDAENDERN)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_LANGUAGE)->EnableWindow(FALSE);
 		 (CButton*)	GetDlgItem(IDC_PAYPAL)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_SUEW)->EnableWindow(FALSE);
	}

	*pResult = 0;
}

void COrderZahlungskPg::OnNMDblclkListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult)
{
	CWnd* pwnd = GetDlgItem(IDAENDERN);
	if (pwnd) {
		if (pwnd->IsWindowEnabled()) 
			OnBearbeiten();
	}
	*pResult = 0;
}

void COrderZahlungskPg::OnBnClickedPaypal()
{
	COrderPayPal dlg;

	if (index < 0) return;
	CAufschlag *pauf = (CAufschlag *) m_ctrlList.GetItemData(index);

	while (pauf->zahlungsparameter.GetSize() < 10) {
		pauf->zahlungsparameter.Add("");
	}

	dlg.m_business = pauf->zahlungsparameter[0];
	dlg.m_description = pauf->zahlungsparameter[1];
	dlg.m_return_pgnr = atoi(pauf->zahlungsparameter[2]);
	dlg.m_cancle_return_pgnr = atoi(pauf->zahlungsparameter[3]);
	dlg.m_currency = pauf->zahlungsparameter[4];

	if (IDOK == dlg.DoModal()) {
		 pauf->zahlungsparameter[0] = dlg.m_business;
		 pauf->zahlungsparameter[1] = dlg.m_description;
		 pauf->zahlungsparameter[2].Format("%d",dlg.m_return_pgnr);
		 pauf->zahlungsparameter[3].Format("%d",dlg.m_cancle_return_pgnr);
		 pauf->zahlungsparameter[4] = dlg.m_currency;
	}
}


void COrderZahlungskPg::OnBnClickedSuew()
{
	COrderSUEW dlg;
	if (index < 0) return;
	CAufschlag *pauf = (CAufschlag *) m_ctrlList.GetItemData(index);

	while (pauf->zahlungsparameter.GetSize() < 10) {
		pauf->zahlungsparameter.Add("");
	}
	dlg.m_user_id = pauf->zahlungsparameter[0];
	dlg.m_project_id = pauf->zahlungsparameter[1];
	dlg.m_password = pauf->zahlungsparameter[2];
	dlg.m_hash = pauf->zahlungsparameter[3];
	dlg.m_password_benach = pauf->zahlungsparameter[4];
	if (IDOK == dlg.DoModal()) {
		 pauf->zahlungsparameter[0] = dlg.m_user_id;
		 pauf->zahlungsparameter[1] = dlg.m_project_id;
		 pauf->zahlungsparameter[2] = dlg.m_password;
		 pauf->zahlungsparameter[3] = dlg.m_hash;
		 pauf->zahlungsparameter[4] = dlg.m_password_benach;
	}

}
