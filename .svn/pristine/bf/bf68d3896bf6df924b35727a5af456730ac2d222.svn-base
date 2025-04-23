// BddAdrDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "BddAdrDlg.h"
#include "CatObj.h"
#include "CatAttrib.h"
#include "IstoolDoc.h"
#include "dbdefines.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CBddAdrDlg 


CBddAdrDlg::CBddAdrDlg(CIstoolDoc* pd, CWnd* pParent /*=NULL*/)
	: CDialog(CBddAdrDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBddAdrDlg)
	m_name = _T("");
	//}}AFX_DATA_INIT
	pdoc = pd;
	m_pDBDefines = new CDBDefines();
}


void CBddAdrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBddAdrDlg)
	DDX_Control(pDX, IDC_DATATYPE, m_datatype);
	DDX_Control(pDX, IDC_NAMENLISTE, m_namenliste);
	DDX_Text(pDX, IDC_NAME, m_name);
	DDV_MaxChars(pDX, m_name, 12);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CBddAdrDlg, CDialog)
	//{{AFX_MSG_MAP(CBddAdrDlg)
	ON_BN_CLICKED(IDC_NAMENHINZU, OnNamenhinzu)
	ON_BN_CLICKED(ID_NAMEN_LOESCHEN, OnNamenLoeschen)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTNSELECT, OnBnClickedBtnselect)
	ON_LBN_DBLCLK(IDC_NAMENLISTE, OnBnClickedBtnselect)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CBddAdrDlg 

BOOL CBddAdrDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
    CCatAttribName *an;

	SetWindowText("Benutzerdefinierte Datenfelder für Adressen");
	// noch kein Datatype für Subitems
	//((CWnd*) GetDlgItem(IDC_DATATYPE))->ShowWindow(SW_HIDE);
	((CWnd*) GetDlgItem(IDC_USE_IN_SUBITEM))->ShowWindow(SW_HIDE);
	((CWnd*) GetDlgItem(IDC_ALLELOESCHEN))->ShowWindow(SW_HIDE);

	POSITION p = CAddressData::extra_attrib_name.GetHeadPosition();
	while(p) {
		an = CAddressData::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			CString dt;
			if ((an->datatype >= 0) && (an->datatype < CCatAttribName::BDD_MAX))  
				m_datatype.GetLBText((int) an->datatype,dt);
			else
				dt = "undefiniert";
			int i = m_namenliste.AddString(an->name + " - " + dt);
			m_namenliste.SetItemData(i,(unsigned long) an);
		}
		CAddressData::extra_attrib_name.GetNext(p);
	}
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CBddAdrDlg::extra_attrib_change_typ(CCatAttribName *a_change, POSITION p_change) {

  // Es wird das bestehende Element gesucht und durch die
  // neuen Daten aus (a_change) ersetzt

  // Bestehenden Eintrag-Index in der Listbox ermitteln (Namensvergleich)
  for (int index = 0;index< m_namenliste.GetCount();index++) {
	 CCatAttribName * a_exist = (CCatAttribName *) m_namenliste.GetItemData(index);

	if (a_exist->name == a_change->name) {
        // Plausibilitäten prüfen
		// Änderung nur für kompatible Formate zulassen
		// Text / Zahl nach Text lang und zurück
		// Dateien / Medien
		BOOL aenderungen_durchfuehren = FALSE;

		switch (a_exist->datatype)
		{
			case CCatAttribName::BDD_TEXTNUM:
			case CCatAttribName::BDD_TEXTLONG:
				if ((a_change->datatype ==  CCatAttribName::BDD_TEXTNUM) || 
					(a_change->datatype == CCatAttribName::BDD_TEXTLONG))
					aenderungen_durchfuehren = TRUE;
				else
					aenderungen_durchfuehren = FALSE;
				break;
			case CCatAttribName::BDD_FILEIMG:
			case CCatAttribName::BDD_FILEHTML:
			case CCatAttribName::BDD_FILEMEDIA:
				if ((a_change->datatype == CCatAttribName::BDD_FILEIMG) || 
					(a_change->datatype == CCatAttribName::BDD_FILEHTML) ||
					(a_change->datatype == CCatAttribName::BDD_FILEMEDIA))
					aenderungen_durchfuehren = TRUE;
				else
					aenderungen_durchfuehren = FALSE;
				break;

			default:
				aenderungen_durchfuehren = FALSE;
				break;
		}

		if (aenderungen_durchfuehren) {
			// 1. Listeneintrag löschen
			m_namenliste.DeleteString(index);
			CString dt;
			m_datatype.GetLBText((int) a_change->datatype,dt);
			// 2. Listeneintrag an selber Position mit neuen Daten wieder eintragen
			m_namenliste.InsertString(index, a_change->name + " - " + dt);
			m_namenliste.SetItemData(index,(unsigned long) a_change);

			// Bestehenden Eintrag in CCatAttribName ändern
			CAddressData::extra_attrib_name.SetAt(p_change, a_change);

			pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			pdoc->SetModifiedFlag(TRUE);
		} else {
			AfxMessageBox("Die Änderung kann nicht durchgeführt werden, da die Datentypen nicht kompatibel sind!\n'Text, Zahlen' kann in 'Text lang' geändert werden und umgekehrt.\nDatei-Datentypen können untereinander verändert werden.\n");
		}
	}
  }
}

void CBddAdrDlg::extra_attrib_new(CCatAttribName *an, BOOLEAN silent) {


	if (!silent) {
		// hinzufügen
		CString dt;
		m_datatype.GetLBText((int) an->datatype,dt);

		int i = m_namenliste.AddString(an->name + " - " + dt);
		m_namenliste.SetItemData(i,(unsigned long) an);
	}

	CAddressData::extra_attrib_name.AddTail(an);
    
	POSITION p = pdoc->myaddresslist.GetHeadPosition();
	while(p) {
		CAddressData *it = pdoc->myaddresslist.GetAt(p);
		CCatAttribData *ad = new CCatAttribData(an);
		ad->np = an; //Verweis auf namen merken
		it->extra_attrib_data.AddTail(ad);
		pdoc->myaddresslist.GetNext(p);
	}
	pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
	pdoc->SetModifiedFlag(TRUE);
}


void CBddAdrDlg::OnNamenhinzu() 
{
	UpdateData();
	if (!m_name.IsEmpty()) {
		if (isdigit(m_name[0])) {
			AfxMessageBox("der Identifier muss mit einem Buchstaben beginnen\n");
			return;
		}
		for (int n = 0; (n < m_name.GetLength()); ++n) {
			if (!isalnum(m_name[n])) {
					AfxMessageBox("der Identifier darf nur Buchstaben und Zahlen enthalten\n");
					return;
			}
		}
		m_name.MakeUpper();

		// Werte aus der Dialogbox lesen
		CCatAttribName * an = new CCatAttribName();
		an->name = m_name;
		an->colname = m_name;
		an->use_in_subitems = FALSE;
		//datentyp		
		int k = m_datatype.GetCurSel(); 
		if (k>=0) { 
			an->datatype = (CCatAttribName::BDD_DTYPE) k;
			an->SetSortType(an->datatype);
		}
		else {
			an->datatype = (CCatAttribName::BDD_DTYPE) 0;
			an->SetSortType(an->datatype);
		}

		// üeberprüfen, ob Name in der DB schon vorhanden
		CStringList* pknownnames = m_pDBDefines->getColNameList("ADR");
		POSITION dbnp = pknownnames->GetHeadPosition();
		while(dbnp) {
			CString kname = pknownnames->GetAt(dbnp); 
			if (m_name==kname) {
				AfxMessageBox("Der Name des Feldes (Identifier) muss eindeutig sein\nEr darf nicht zu den bereits definierten Feldern der Datenbanktabelle gehören\nBitte einen anderen Namen wählen.\n");
				delete an;
				return;
			}
			pknownnames->GetNext(dbnp);
		}

		POSITION np = CAddressData::extra_attrib_name.GetHeadPosition();
		while(np) {
 			CCatAttribName *ac = CAddressData::extra_attrib_name.GetAt(np); 
			if (m_name==ac->name) {
				CString msg;
				msg.Format("Wollen Sie den Datentyp des benutzerdefinierten Feldes\n'%s'\nändern?\n", m_name);
				int ret = AfxMessageBox(msg, MB_ICONQUESTION + MB_YESNO + MB_DEFBUTTON2);
				if (ret==IDYES) {
					// benutzerdefiniertes Feld ändern an = neue Daten, np = Listenpointer
				    extra_attrib_change_typ(an, np);
				}
				return;
			}
			CAddressData::extra_attrib_name.GetNext(np);
		}

		if (!CCatAttribName::UniqueBDName(m_name)) {
			AfxMessageBox("Der Name des Feldes (Identifier) muss eindeutig sein\nEr darf auch nicht bei den übrigen benutzerdef. Feldern definiert sein)\n");
			delete an;
			return;
		}
		
        // Neues benutzerdefiniertes Feld eintragen
	    extra_attrib_new(an,false);
	}
	UpdateData(FALSE);
}

void CBddAdrDlg::OnNamenLoeschen() 
{
	int index = m_namenliste.GetCurSel();
	if (index >= 0) {
		CCatAttribName * an = (CCatAttribName *) m_namenliste.GetItemData(index);

		POSITION p = CAddressData::extra_attrib_name.GetHeadPosition();
		while(p) {
			if (an == CAddressData::extra_attrib_name.GetAt(p)) {
				CAddressData::extra_attrib_name.RemoveAt(p);
				POSITION i = pdoc->myaddresslist.GetHeadPosition();
				while(i) { // für alle Adressen
					CAddressData *u = pdoc->myaddresslist.GetAt(i);
					POSITION p = u->extra_attrib_data.GetHeadPosition();
					while(p) { // für alle Data Einträge
						CCatAttribData * ad = u->extra_attrib_data.GetAt(p);
						if (an == ad->np) {
							u->extra_attrib_data.RemoveAt(p);
							delete ad;
							break;
						}
						u->extra_attrib_data.GetNext(p);
					}
					pdoc->myaddresslist.GetNext(i);
				}
			}
			CAddressData::extra_attrib_name.GetNext(p);
		}
		m_namenliste.DeleteString(index);
		pdoc->SetModifiedFlag(TRUE);
		pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
	}
}


void CBddAdrDlg::OnOK() 
{

	CDialog::OnOK();
}

void CBddAdrDlg::OnBnClickedBtnselect()
{
	int index = m_namenliste.GetCurSel();
	if (index >= 0) {
		CCatAttribName * an = (CCatAttribName *) m_namenliste.GetItemData(index);
		m_name.SetString(an->name);
		m_datatype.SetCurSel(an->datatype);
		UpdateData(FALSE);
	}
}