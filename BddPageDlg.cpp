// BddDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "IstoolMView.h"
#include "IstoolDoc.h"
#include "autogenimage.h"
#include "DbReplication.h"
#include "dbdefines.h"
#include "BddPageDlg.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CBddPageDlg 


CBddPageDlg::CBddPageDlg(CIstoolDoc* pd, CWnd* pParent /*=NULL*/)
	: CDialog(CBddPageDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBddPageDlg)
	m_name = _T("");
	m_use_in_subitem = FALSE;
	//}}AFX_DATA_INIT
	pdoc = pd;
	m_pDBDefines = new CDBDefines();

}


void CBddPageDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBddPageDlg)
	DDX_Control(pDX, IDC_DATATYPE, m_datatype);
	DDX_Control(pDX, IDC_NAMENLISTE, m_namenliste);
	DDX_Text(pDX, IDC_NAME, m_name);
	DDV_MaxChars(pDX, m_name, 12);
	DDX_Check(pDX, IDC_USE_IN_SUBITEM, m_use_in_subitem);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CBddPageDlg, CDialog)
	//{{AFX_MSG_MAP(CBddPageDlg)
	ON_BN_CLICKED(IDC_NAMENHINZU, OnNamenhinzu)
	ON_BN_CLICKED(ID_NAMEN_LOESCHEN, OnNamenLoeschen)
	ON_BN_CLICKED(IDC_ALLELOESCHEN, OnAlleloeschen)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTNSELECT, OnBnClickedBtnselect)
	ON_LBN_DBLCLK(IDC_NAMENLISTE, OnBnClickedBtnselect)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CBddPageDlg 

BOOL CBddPageDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
    CCatAttribName *an;

	((CWnd*) GetDlgItem(IDC_KUNDEN_TEXT))->ShowWindow(SW_HIDE);
	((CWnd*) GetDlgItem(IDC_USE_IN_SUBITEM))->ShowWindow(SW_HIDE);


	SetWindowText("Benutzerdefinierte Datenfelder für Seiten");
	POSITION p = CPage::extra_attrib_name.GetHeadPosition();
	while(p) {
		an = CPage::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			CString dt;
			if ((an->datatype >= 0) && (an->datatype < CCatAttribName::BDD_MAX))  
				m_datatype.GetLBText((int) an->datatype,dt);
			else
				dt = "undefiniert";

			int i = m_namenliste.AddString(an->name + " - " + dt);
			m_namenliste.SetItemData(i,(unsigned long) an);
		}
		CPage::extra_attrib_name.GetNext(p);
	}
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CBddPageDlg::extra_attrib_change_typ(CCatAttribName *a_change, POSITION p_change) {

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
			CPage::extra_attrib_name.SetAt(p_change, a_change);

			pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			pdoc->SetModifiedFlag(TRUE);

		} else {
			AfxMessageBox("Die Änderung kann nicht durchgeführt werden, da die Datentypen nicht kompatibel sind!\n'Text, Zahlen' kann in 'Text lang' geändert werden und umgekehrt.\nDatei-Datentypen können untereinander verändert werden.\n");
		}
	}
  }
}

void CBddPageDlg::extra_attrib_new(CCatAttribName *an) {

	// hinzufügen
	CString dt;
	m_datatype.GetLBText((int) an->datatype,dt);
	if (an->use_in_subitems) dt += " [VAR]";
	int i = m_namenliste.AddString(an->name + " - " + dt);
	m_namenliste.SetItemData(i,(unsigned long) an);
	CPage::extra_attrib_name.AddTail(an);

	// für alle Subkataloge Feldzuordnung für Import
	POSITION p = pISTOOLDOC->mysubcatalogs.GetHeadPosition();
	while (p) {
		CSubCatalog* pSubcat = pISTOOLDOC->mysubcatalogs.GetAt(p);
		
		od_selected_attrib *pNew = new od_selected_attrib;
		pNew->description = an->name;
		pSubcat->subcat_page_extra_attribs.AddTail(pNew);

		pISTOOLDOC->mysubcatalogs.GetNext(p);
	}



	{
		POSITION p = pdoc->mypages.GetHeadPosition();
		while(p) {
			CPage *pg = pdoc->mypages.GetAt(p);
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an; //Verweis auf namen merken
			pg->extra_attrib_data.AddTail(ad);
			CPageEx *pgx = pg->pageexroot;
			while (pgx) { // für alle Subkataloge
				CCatAttribData *ad = new CCatAttribData(an);
				ad->np = an;
				pgx->extra_attrib_data.AddTail(ad);
				pgx=pgx->next;
			}
 			pdoc->mypages.GetNext(p);
		}
	}

	pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
	pdoc->SetModifiedFlag(TRUE);
}

void CBddPageDlg::OnNamenhinzu() 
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
		CStringList* pknownnames = m_pDBDefines->getColNameList("PAGE");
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

		POSITION np = CPage::extra_attrib_name.GetHeadPosition();
		while(np) {
			CCatAttribName *ac = CPage::extra_attrib_name.GetAt(np); 
			if (m_name==ac->name) {
				CString msg;
				msg.Format("Wollen Sie den Datentyp des benutzerdefinierten Feldes\n'%s'\nändern?\n", m_name);
				int ret = AfxMessageBox(msg, MB_ICONQUESTION + MB_YESNO + MB_DEFBUTTON2);
				if (ret==IDYES) {
					// benutzerdefiniertes Feld ändern an = neue Daten, np = Listenpointer
					// Nutzung in Varianten bleibt wie sie war und wird aus dem alten an den 
					// geänderten Eintrag stillschweigend übergeben
				    extra_attrib_change_typ(an, np);
				}
				return; //
				
			}
			CPage::extra_attrib_name.GetNext(np);
		}
       // Neues benutzerdefiniertes Feld eintragen
	   extra_attrib_new(an);
	}
	UpdateData(FALSE);
}

void CBddPageDlg::OnNamenLoeschen() 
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
		p = CPage::extra_attrib_name.GetHeadPosition();
		while(p) {
			if (an == CPage::extra_attrib_name.GetAt(p)) break;
			CPage::extra_attrib_name.GetNext(p);
		}
		if (!p) {AfxMessageBox("interner Fehler 1 CBddPageDlg::OnNamenLoeschen\n");return;}

		POSITION i = pdoc->mypages.GetHeadPosition();
		while(i) { 
			// für alle Pages
			CPage *pg = pdoc->mypages.GetAt(i);
			POSITION p = pg->extra_attrib_data.GetHeadPosition();
		
			while(p) { // für alle Data Einträge
				CCatAttribData * ad = pg->extra_attrib_data.GetAt(p);
				if (an->name == ad->np->name) {
					pg->extra_attrib_data.RemoveAt(p);
					delete ad;
					break;
				}
				pg->extra_attrib_data.GetNext(p);
			}
			CPageEx *pgx = pg->pageexroot;
			while (pgx) { // für alle Subkataloge
				POSITION p = pgx->extra_attrib_data.GetHeadPosition();
				while(p) { // für alle Data Einträge
					CCatAttribData * ad = pgx->extra_attrib_data.GetAt(p);
					if (an->name == ad->np->name) {
						pgx->extra_attrib_data.RemoveAt(p);
						delete ad;
						break;
					}
					pgx->extra_attrib_data.GetNext(p);
				}
				pgx=pgx->next;
			}
			pdoc->mypages.GetNext(i);
		}
		
		//endgültig löschen
		m_namenliste.DeleteString(index);
		CPage::extra_attrib_name.RemoveAt(p);

		// auch für Subcat löschen
		// Feldzuordnung für Import löschen
		p = pISTOOLDOC->mysubcatalogs.GetHeadPosition();
		while (p) {
			CSubCatalog* pSubcat = pISTOOLDOC->mysubcatalogs.GetAt(p);
			POSITION ps = pSubcat->subcat_page_extra_attribs.GetHeadPosition();
			while (ps) {
				od_selected_attrib* pAttr = pSubcat->subcat_page_extra_attribs.GetAt(ps);
				if (pAttr->GetFieldName() == an->name) {
					pSubcat->subcat_page_extra_attribs.RemoveAt(ps);
					delete pAttr;
					break;
				}
				pSubcat->subcat_page_extra_attribs.GetNext(ps);
			}
			pISTOOLDOC->mysubcatalogs.GetNext(p);
		}

		delete an; 

		pdoc->SetModifiedFlag(TRUE);
		pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
	}
}

void CBddPageDlg::OnOK() 
{
	CDialog::OnOK();
}

void CBddPageDlg::OnAlleloeschen() 
{
	POSITION i = pdoc->mypages.GetHeadPosition();
	while(i) { 
		// für alle Items
		CPage *pg = pdoc->mypages.GetAt(i);
		//pg->extra_attrib_data.RemoveAll();
		while (pg->extra_attrib_data.GetCount()) delete pg->extra_attrib_data.RemoveHead();
		CPageEx *pgx = pg->pageexroot;
		while (pgx) { // für alle Subkataloge
			while (pgx->extra_attrib_data.GetCount()) delete pg->extra_attrib_data.RemoveHead();
			pgx=pgx->next;
		}
		pdoc->mypages.GetNext(i);
	}
	//endgültig löschen
	m_namenliste.DeleteString(0);

	// Benutzerdefinierte Nameneintäge entfernen
	POSITION pos1,pos2;
	for( pos1 = CPage::extra_attrib_name.GetHeadPosition(); ( pos2 = pos1 ) != NULL; )
	{
	   if( ( ((CCatAttribName*) CPage::extra_attrib_name.GetNext( pos1 ))->datatype) 
		   < CCatAttribName::BDD_DTYPE::BDD_MAX)
	   {
		   /* AutoScaleImageList abgleichen */
			CCatAttribName* pcan = CPage::extra_attrib_name.GetAt(pos2);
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
		   CPage::extra_attrib_name.RemoveAt( pos2 );
	   }
	}
	pdoc->SetModifiedFlag(TRUE);
	pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
}


void CBddPageDlg::OnBnClickedBtnselect()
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
