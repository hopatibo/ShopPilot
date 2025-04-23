// BddDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "BddDlg.h"
#include "CatObj.h"
#include "IstoolMView.h"
#include "IstoolDoc.h"
#include ".\bdddlg.h"
#include "autogenimage.h"
#include "DbReplication.h"
#include "dbdefines.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CBddDlg 


CBddDlg::CBddDlg(CIstoolDoc* pd, CWnd* pParent /*=NULL*/)
	: CDialog(CBddDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBddDlg)
	m_name = _T("");
	m_use_in_subitem = FALSE;
	//}}AFX_DATA_INIT
	pdoc = pd;
	m_pDBDefines = new CDBDefines();

}


void CBddDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBddDlg)
	DDX_Control(pDX, IDC_DATATYPE, m_datatype);
	DDX_Control(pDX, IDC_NAMENLISTE, m_namenliste);
	DDX_Text(pDX, IDC_NAME, m_name);
	DDV_MaxChars(pDX, m_name, 12);
	DDX_Check(pDX, IDC_USE_IN_SUBITEM, m_use_in_subitem);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CBddDlg, CDialog)
	//{{AFX_MSG_MAP(CBddDlg)
	ON_BN_CLICKED(IDC_NAMENHINZU, OnNamenhinzu)
	ON_BN_CLICKED(ID_NAMEN_LOESCHEN, OnNamenLoeschen)
	ON_BN_CLICKED(IDC_ALLELOESCHEN, OnAlleloeschen)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTNSELECT, OnBnClickedBtnselect)
	ON_LBN_DBLCLK(IDC_NAMENLISTE, OnBnClickedBtnselect)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CBddDlg 

BOOL CBddDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
    CCatAttribName *an;

	((CWnd*) GetDlgItem(IDC_KUNDEN_TEXT))->ShowWindow(SW_HIDE);

	SetWindowText("Benutzerdefinierte Datenfelder für Artikel");
	POSITION p = CItem::extra_attrib_name.GetHeadPosition();
	while(p) {
		an = CItem::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			CString dt;
			if ((an->datatype >= 0) && (an->datatype < CCatAttribName::BDD_MAX))  
				m_datatype.GetLBText((int) an->datatype,dt);
			else
				dt = "undefiniert";
			if (an->use_in_subitems) dt += " [VAR]";
			int i = m_namenliste.AddString(an->name + " - " + dt);
			m_namenliste.SetItemData(i,(unsigned long) an);
		}
		CItem::extra_attrib_name.GetNext(p);
	}
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CBddDlg::extra_attrib_change_typ(CCatAttribName *a_change, POSITION p_change) {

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
			if (a_change->use_in_subitems) dt += " [VAR]";
			// 2. Listeneintrag an selber Position mit neuen Daten wieder eintragen
			m_namenliste.InsertString(index, a_change->name + " - " + dt);
			m_namenliste.SetItemData(index,(unsigned long) a_change);

			// Bestehenden Eintrag in CCatAttribName ändern
			CItem::extra_attrib_name.SetAt(p_change, a_change);

			pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			pdoc->SetModifiedFlag(TRUE);

		} else {
			AfxMessageBox("Die Änderung kann nicht durchgeführt werden, da die Datentypen nicht kompatibel sind!\n'Text, Zahlen' kann in 'Text lang' geändert werden und umgekehrt.\nDatei-Datentypen können untereinander verändert werden.\n");
		}
	}
  }
}

void CBddDlg::extra_attrib_new(CCatAttribName *an, bool silent) {

	// hinzufügen

	if (!silent) {
		CString dt;
		m_datatype.GetLBText((int) an->datatype,dt);
		if (an->use_in_subitems) dt += " [VAR]";
		int i = m_namenliste.AddString(an->name + " - " + dt);
		m_namenliste.SetItemData(i,(unsigned long) an);
	}
	CItem::extra_attrib_name.AddTail(an);

	{
		POSITION p = pdoc->myitems.GetHeadPosition();
		while(p) {
			CItem *it = pdoc->myitems.GetAt(p);
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an; //Verweis auf namen merken
			it->extra_attrib_data.AddTail(ad);
			pdoc->myitems.GetNext(p);
		}
	}

	if (an->use_in_subitems) {
		POSITION p = pdoc->mysubitems.GetHeadPosition();
		while(p) {
			CSubItem *si = pdoc->mysubitems.GetAt(p);
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an; //Verweis auf namen merken
			si->extra_attrib_data.AddTail(ad);
			pdoc->mysubitems.GetNext(p);
		}
	}
	pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
	pdoc->SetModifiedFlag(TRUE);
}

void CBddDlg::OnNamenhinzu() 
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
		an->use_in_subitems = m_use_in_subitem;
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
		CStringList* pknownnames = m_pDBDefines->getColNameList("ITEM");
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

		POSITION np = CItem::extra_attrib_name.GetHeadPosition();
		while(np) {
			CCatAttribName *ac = CItem::extra_attrib_name.GetAt(np); 
			if (m_name==ac->name) {
				CString msg;
				msg.Format("Wollen Sie den Datentyp des benutzerdefinierten Feldes\n'%s'\nändern?\n", m_name);
				int ret = AfxMessageBox(msg, MB_ICONQUESTION + MB_YESNO + MB_DEFBUTTON2);
				if (ret==IDYES) {
					// benutzerdefiniertes Feld ändern an = neue Daten, np = Listenpointer
					// Nutzung in Varianten bleibt wie sie war und wird aus dem alten an den 
					// geänderten Eintrag stillschweigend übergeben
					an->use_in_subitems = ac->use_in_subitems;
				    extra_attrib_change_typ(an, np);
				}
				return; //
				
			}
			CItem::extra_attrib_name.GetNext(np);
		}
		
		if (!CCatAttribName::UniqueBDName(m_name)) {
			AfxMessageBox("Der Name des Feldes (Identifier) muss eindeutig sein\nEr darf auch nicht bei den übrigen benutzerdef. Feldern definiert sein)\n");
			delete an;
			return;
		}
		
       // Neues benutzerdefiniertes Feld eintragen
	   extra_attrib_new(an);
	}
	UpdateData(FALSE);
}

void CBddDlg::OnNamenLoeschen() 
{
	int index = m_namenliste.GetCurSel();
	if (index >= 0) {
		CCatAttribName * an = (CCatAttribName *) m_namenliste.GetItemData(index);
		// falls angzeigt (Kopfzeile Artikellsite) Spalte löschen
		an->visible = FALSE;
		pdoc->m_pMListView->refreshView();

		/* AutoScaleImageList abgleichen */
		POSITION p = pdoc->myautogenimages.GetHeadPosition();
		while (p) {
			CAutoGenImage* pScale = pdoc->myautogenimages.GetAt(p);
			if (pScale->getField() == an->name) {
				// AutoScaleImage für dieses Feld
				POSITION delpos = p;
				pdoc->myautogenimages.GetNext(p);
				pdoc->myautogenimages.RemoveAt(delpos);	
			} else {
				// War das zu löschende Feld als Quelle eingetragen?
				if (pScale->getSrc() == an->name) {
					// Dann die Quelle auch entfernen
					pScale->setSrc("");
				}
				pdoc->myautogenimages.GetNext(p);
			}
		}

		// In Namenliste suchen
		p = CItem::extra_attrib_name.GetHeadPosition();
		while(p) {
			if (an == CItem::extra_attrib_name.GetAt(p)) break;
			CItem::extra_attrib_name.GetNext(p);
		}
		if (!p) {AfxMessageBox("interner Fehler 1 CBddDlg::OnNamenLoeschen\n");return;}

		POSITION i = pdoc->myitems.GetHeadPosition();
		while(i) { 
			// für alle Items
			CItem *it = pdoc->myitems.GetAt(i);
			POSITION p = it->extra_attrib_data.GetHeadPosition();
		
			while(p) { // für alle Data Einträge
				CCatAttribData * ad = it->extra_attrib_data.GetAt(p);
				if (an->name == ad->np->name) {
					it->extra_attrib_data.RemoveAt(p);
					delete ad;
					break;
				}
				it->extra_attrib_data.GetNext(p);
			}
			pdoc->myitems.GetNext(i);
		}
		// wird der Name für Subitems (Varianten) verwendet ?
		if (1) { //(an->use_in_subitems) {
			POSITION s = pdoc->mysubitems.GetHeadPosition();
			while(s) {
				// für alle	SubItems
				CSubItem *si = pdoc->mysubitems.GetAt(s);

				POSITION p = si->extra_attrib_data.GetHeadPosition();
				while(p) { // für alle Data Einträge
					CCatAttribData * ad = si->extra_attrib_data.GetAt(p);
					if (an->name == ad->np->name) {
						si->extra_attrib_data.RemoveAt(p);
						delete ad;
						break;
					}
					si->extra_attrib_data.GetNext(p);
				}
				pdoc->mysubitems.GetNext(s);
			}
		}
		
		//endgültig löschen
		m_namenliste.DeleteString(index);
		CItem::extra_attrib_name.RemoveAt(p);
		delete an;

		pdoc->SetModifiedFlag(TRUE);
		pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
	}
}

void CBddDlg::OnOK() 
{
	CDialog::OnOK();
}

void CBddDlg::OnAlleloeschen() 
{
	// In Namenliste suchen
	POSITION p = CItem::extra_attrib_name.GetHeadPosition();
	while(p) {
		POSITION i = pdoc->myitems.GetHeadPosition();
		while(i) { 
			// für alle Items
			CItem *it = pdoc->myitems.GetAt(i);
			//it->extra_attrib_data.RemoveAll();
			while (it->extra_attrib_data.GetCount()) delete it->extra_attrib_data.RemoveHead();
			pdoc->myitems.GetNext(i);
		}
		POSITION s = pdoc->mysubitems.GetHeadPosition();
		while(s) {
			// für alle	SubItems
			CSubItem *si = pdoc->mysubitems.GetAt(s);
			//si->extra_attrib_data.RemoveAll();
			while (si->extra_attrib_data.GetCount()) delete si->extra_attrib_data.RemoveHead();
			pdoc->mysubitems.GetNext(s);
		}
		CItem::extra_attrib_name.GetNext(p);
		//endgültig löschen

		m_namenliste.DeleteString(0);
	}

	// Benutzerdefinierte Nameneintäge entfernen
	POSITION pos1,pos2;
	for( pos1 = CItem::extra_attrib_name.GetHeadPosition(); ( pos2 = pos1 ) != NULL; )
	{
	   if( ( ((CCatAttribName*) CItem::extra_attrib_name.GetNext( pos1 ))->datatype) 
		   < CCatAttribName::BDD_DTYPE::BDD_MAX)
	   {
		   /* AutoScaleImageList abgleichen */
			CCatAttribName* pcan = CItem::extra_attrib_name.GetAt(pos2);
			POSITION p1 = pdoc->myautogenimages.GetHeadPosition();
			while (p1) {
				CAutoGenImage* pScale = pdoc->myautogenimages.GetAt(p1);
				if (pScale->getField() == pcan->name) {
					// AutoScaleImage für dieses Feld
					POSITION delpos = p1;
					pdoc->myautogenimages.GetNext(p1);
					pdoc->myautogenimages.RemoveAt(delpos);	
				} else {
					// War das zu löschende Feld als Quelle eingetragen?
					if (pScale->getSrc() == pcan->name) {
						// Dann die Quelle auch entfernen
						pScale->setSrc("");
					}
					pdoc->myautogenimages.GetNext(p1);
				}
			}
		   CItem::extra_attrib_name.RemoveAt( pos2 );
	   }
	}
	pdoc->SetModifiedFlag(TRUE);
	pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
}


void CBddDlg::OnBnClickedBtnselect()
{
	int index = m_namenliste.GetCurSel();
	if (index >= 0) {
		CCatAttribName * an = (CCatAttribName *) m_namenliste.GetItemData(index);
		m_name.SetString(an->name);
		m_datatype.SetCurSel(an->datatype);
		m_use_in_subitem = an->use_in_subitems;
		UpdateData(FALSE);
	}
}
