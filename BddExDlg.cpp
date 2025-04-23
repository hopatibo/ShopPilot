// BddExDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "CatAttrib.h"
#include "IstoolDoc.h"
#include "BddExDlg.h"
#include "dbdefines.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CBddExDlg 


CBddExDlg::CBddExDlg(CIstoolDoc* pd, CWnd* pParent /*=NULL*/)
	: CDialog(CBddExDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBddExDlg)
	m_name = _T("");
	//}}AFX_DATA_INIT
	pdoc = pd;
	m_pDBDefines = new CDBDefines();

	ers_displaynames.InsertAt(0,"Produktbeschr. (idescription)");
	ers_realnames.InsertAt(0,"idescription");
	ers_datatype.InsertAt(0,CCatAttribName::BDD_TEXTNUM);

	ers_displaynames.InsertAt(1,"Detailbeschr. (xddescription)");
	ers_realnames.InsertAt(1,"xddescription");
	ers_datatype.InsertAt(1,CCatAttribName::BDD_TEXTLONG);

	ers_displaynames.InsertAt(2,"Detailvorlage (xdtemplate)");
	ers_realnames.InsertAt(2,"xdtemplate");
	ers_datatype.InsertAt(2,CCatAttribName::BDD_FILEHTML);
}


void CBddExDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBddExDlg)
	DDX_Control(pDX, IDC_DATATYPE, m_datatype);
	DDX_Control(pDX, IDC_NAMENLISTE, m_namenliste);
	DDX_Text(pDX, IDC_NAME, m_name);
	DDV_MaxChars(pDX, m_name, 16);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_ERSETZUNG, m_ersetzung);
}


BEGIN_MESSAGE_MAP(CBddExDlg, CDialog)
	//{{AFX_MSG_MAP(CBddExDlg)
	ON_BN_CLICKED(IDC_NAMENHINZU, OnNamenhinzu)
	ON_BN_CLICKED(IDC_NAMENHINZU2, OnNamenhinzu2)
	ON_BN_CLICKED(ID_NAMEN_LOESCHEN, OnNamenLoeschen)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTNSELECT, OnBnClickedBtnselect)
	ON_LBN_DBLCLK(IDC_NAMENLISTE, OnBnClickedBtnselect)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CBddExDlg 

BOOL CBddExDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
    CCatAttribName *an;

	SetWindowText("Benutzerdefinierte Datenfelder für Artikel aus Subkatalog");

	POSITION p = CItemEx::extra_attrib_name.GetHeadPosition();
	while(p) {
		an = CItemEx::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty()) {
		CString dt;
		if ((an->datatype >= 0) && (an->datatype < CCatAttribName::BDD_MAX))  
			m_datatype.GetLBText((int) an->datatype,dt);
		else
			dt = "undefiniert";

		int i = m_namenliste.AddString(an->name + " - " + dt);
			m_namenliste.SetItemData(i,(unsigned long) an);
		}
		CItemEx::extra_attrib_name.GetNext(p);
	}

	for (int i=0; i < ers_realnames.GetCount(); ++i) {
		ers_index.InsertAt(i,m_ersetzung.InsertString(i,ers_displaynames[i]));
	}
	
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CBddExDlg::extra_attrib_change_typ(CCatAttribName *a_change, POSITION p_change) {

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
			CItemEx::extra_attrib_name.SetAt(p_change, a_change);

			pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			pdoc->SetModifiedFlag(TRUE);
		} else {
			AfxMessageBox("Die Änderung kann nicht durchgeführt werden, da die Datentypen nicht kompatibel sind!\n'Text, Zahlen' kann in 'Text lang' geändert werden und umgekehrt.\nDatei-Datentypen können untereinander verändert werden.\n");
		}
	}
  }
}


void CBddExDlg::extra_attrib_new(CCatAttribName *an) {

	// hinzufügen
	CString dt;
	m_datatype.GetLBText((int) an->datatype,dt);

	InsertNewName(an,dt);
}

void CBddExDlg::OnNamenhinzu2() 
{
		CString name;
		int k = m_ersetzung.GetCurSel();
		CCatAttribName * an = new CCatAttribName();

		if (k>=0) {
			int i;
			for (i=0; i < ers_realnames.GetCount(); ++i) {
				int z = ers_index[i];
				if ( z == k) {
					name = ers_realnames[i];
					break;
				}
			}
			name = ers_realnames[i];
			// üeberprüfen, ob Name schon vorhanden
			CStringList* pknownnames = m_pDBDefines->getColNameList("SITM");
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

			CString dt = "";
			an->use_in_subitems = FALSE; //m_use_in_subitem;
			an->name = name;
			an->colname = name;
			an->datatype = ers_datatype[i];
			m_datatype.GetLBText((int) an->datatype,dt);  // Text zum Datentyp
			InsertNewName(an,dt);
		}
}

void CBddExDlg::OnNamenhinzu() 
{
	UpdateData();
	CCatAttribName * an = new CCatAttribName();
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

		// üeberprüfen, ob Name schon vorhanden
		CStringList* pknownnames = m_pDBDefines->getColNameList("SITM");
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

		// Werte aus der Dialogbox lesen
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
		// üeberprüfen, ob Name schon vorhanden
		POSITION np = CItemEx::extra_attrib_name.GetHeadPosition();
		while(np) {
			CCatAttribName *ac = CItemEx::extra_attrib_name.GetAt(np); 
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
			CItemEx::extra_attrib_name.GetNext(np);
		}		

		// Spezialfall: In CItem darf das Feld auch vorkommen, sonst nirgends!
		BOOL bFound = FALSE;
		{
			POSITION np = CItem::extra_attrib_name.GetHeadPosition();
			while(np) {
 				CCatAttribName *an = CItem::extra_attrib_name.GetAt(np); 
				if (m_name==an->name) {
					bFound = TRUE; break;
				}
				CItem::extra_attrib_name.GetNext(np);
			}
		}

		if (!bFound) { // Falls nicht in ITEM angelegt hier alle anderen ausschliessen!
			if (!CCatAttribName::UniqueBDName(m_name)) {
				AfxMessageBox("Der Name des Feldes (Identifier) muss eindeutig sein\nEr darf auch nicht bei den übrigen benutzerdef. Feldern definiert sein)\n");
				delete an;
				return;
			}
		}
		
        // Neues benutzerdefiniertes Feld eintragen
	    extra_attrib_new(an);
	}
}

void CBddExDlg::InsertNewName(CCatAttribName *an, CString dt) {

	int k = m_namenliste.AddString(an->name + " - " + dt);
	m_namenliste.SetItemData(k,(unsigned long) an);

	CItemEx::extra_attrib_name.AddTail(an);

	POSITION p = pdoc->myitems.GetHeadPosition();
	while(p) {
		CItem *it = pdoc->myitems.GetAt(p);
		CItemEx* ie = it->itemexroot;
		while (ie) { // für alle Itemex
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an; //Verweis auf namen merken
			ad->name = an->name;
			ie->extra_attrib_data.AddTail(ad);
			ie=ie->next;
		}
		pdoc->myitems.GetNext(p);
	}

	// Feldzuordnung für Import
	p = pISTOOLDOC->mysubcatalogs.GetHeadPosition();
	while (p) {
		CSubCatalog* pSubcat = pISTOOLDOC->mysubcatalogs.GetAt(p);
		
		od_selected_attrib *pNew = new od_selected_attrib;
		pNew->description = an->name;
		pSubcat->subcat_extra_attribs.AddTail(pNew);

		pISTOOLDOC->mysubcatalogs.GetNext(p);
	}

	pdoc->SetModifiedFlag(TRUE);
	pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
	UpdateData(FALSE);
}


void CBddExDlg::OnNamenLoeschen() 
{
	int index = m_namenliste.GetCurSel();
	if (index >= 0) {
		CCatAttribName * an = (CCatAttribName *) m_namenliste.GetItemData(index);

		POSITION p = CItemEx::extra_attrib_name.GetHeadPosition();
		while(p) {
			if (an == CItemEx::extra_attrib_name.GetAt(p)) {
				CItemEx::extra_attrib_name.RemoveAt(p);
				POSITION i = pdoc->myitems.GetHeadPosition();
				while(i) { // für alle Items
					CItem *it = pdoc->myitems.GetAt(i);
					CItemEx* ie = it->itemexroot;
					while (ie) { // für alle Itemex
						POSITION p = ie->extra_attrib_data.GetHeadPosition();
						while(p) { // für alle Data Einträge
							CCatAttribData * ad = ie->extra_attrib_data.GetAt(p);
							if (an == ad->np) {
								ie->extra_attrib_data.RemoveAt(p);
								delete ad;
								break;
							}
							it->extra_attrib_data.GetNext(p);
						}
						ie=ie->next;
					}
					it->extra_attrib_data.GetNext(i);
				}
				break;
			}
			CItem::extra_attrib_name.GetNext(p);
		}

		// Feldzuordnung für Import löschen
		p = pISTOOLDOC->mysubcatalogs.GetHeadPosition();
		while (p) {
			CSubCatalog* pSubcat = pISTOOLDOC->mysubcatalogs.GetAt(p);
			POSITION ps = pSubcat->subcat_extra_attribs.GetHeadPosition();
			while (ps) {
				od_selected_attrib* pAttr = pSubcat->subcat_extra_attribs.GetAt(ps);
				if (pAttr->GetFieldName() == an->name) {
					pSubcat->subcat_extra_attribs.RemoveAt(ps);
					delete pAttr;
					break;
				}
				pSubcat->subcat_extra_attribs.GetNext(ps);
			}
			pISTOOLDOC->mysubcatalogs.GetNext(p);
		}

		m_namenliste.DeleteString(index);
		pdoc->SetModifiedFlag(TRUE);
		pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
	}
}


void CBddExDlg::OnOK() 
{

	CDialog::OnOK();
}



void CBddExDlg::OnBnClickedBtnselect()
{
	int index = m_namenliste.GetCurSel();
	if (index >= 0) {
		CCatAttribName * an = (CCatAttribName *) m_namenliste.GetItemData(index);
		m_name.SetString(an->name);
		m_datatype.SetCurSel(an->datatype);
		UpdateData(FALSE);
	}
}
