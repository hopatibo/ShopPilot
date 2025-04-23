// od_tabselect_subcat.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"

#include "od_catsets.h"
#include "od_Bulkset.h"
#include "catattrib.h"
#include "doimport.h"
#include "istooldoc.h"
#include "shop.h"
#include "util.h"
#include ".\od_tabselect_subcat.h"
#include "od_tabattrib_mapping.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld od_tabselect_subcat 

od_tabselect_subcat::od_tabselect_subcat(CIstoolDoc *doc, CSubCatalog *subcat, CWnd* pParent /*=NULL*/)
	: CDialog(od_tabselect_subcat::IDD, pParent)
{
	//{{AFX_DATA_INIT(od_tabselect_subcat)
	m_subcattab = _T("");
	m_subcattab_pages = _T("");
	//}}AFX_DATA_INIT
	m_pColumnset = NULL;
	mydoc = doc;
	mysubcat = subcat;
}


void od_tabselect_subcat::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(od_tabselect_subcat)
	DDX_Control(pDX, IDC_ZUANSICHT1, m_zuansicht1);
	DDX_Control(pDX, IDC_ZUANSICHT2, m_zuansicht_pages);
	DDX_Control(pDX, IDC_LIST1, m_list);
	DDX_Radio(pDX, IDC_RADIO, m_radio);
	DDX_Radio(pDX, IDC_RADIO1, m_radio_pages);
	DDX_Text(pDX, IDC_DATENQUELLE_ANZ, m_db_name);
	DDX_Text(pDX, IDC_USERREC, m_subcattab);
	DDX_Text(pDX, IDC_USERREC2, m_subcattab_pages);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(od_tabselect_subcat, CDialog)
	//{{AFX_MSG_MAP(od_tabselect_subcat)
	ON_BN_CLICKED(IDC_TOUSERREC, OnToUserRec)
	ON_BN_CLICKED(IDC_TOUSERREC2, OnToUserRec2)
	ON_BN_CLICKED(IDC_ZUO_USERREC, OnZuoUserRec)
	ON_BN_CLICKED(ID_START, OnStart)
	ON_BN_CLICKED(IDOK, OnOk)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_CONVERT, OnBnClickedConvert)
	ON_BN_CLICKED(IDC_TOUSERREC3, OnBnClickedTouserrec3)
	ON_BN_CLICKED(IDC_TOUSERREC4, OnBnClickedTouserrec4)
	ON_BN_CLICKED(IDC_ZUO_USERREC2, OnBnClickedZuoUserrec2)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// od_tabselect_subcat message handlers

BOOL od_tabselect_subcat::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetWindowText((CString)"Zuordnung der Tabelle für Subkatalog - " + mysubcat->name); 

	zuord.LoadBitmap(IDB_ZUWEISEN);
	loesch.LoadBitmap(IDB_LOESCHEN);

	((CButton*) GetDlgItem(IDC_TOUSERREC))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_TOUSERREC2))->SetBitmap(HBITMAP(loesch));

	((CButton*) GetDlgItem(IDC_TOUSERREC3))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_TOUSERREC4))->SetBitmap(HBITMAP(loesch));

	// Alles löschen
	m_list.DeleteAllItems();
	while (m_list.DeleteColumn(0));

	BOOL bEnable = FALSE;
	if (m_subcattab.GetLength()) bEnable = TRUE;
	
	GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(bEnable);
	GetDlgItem(IDC_ZUO_USERREC2)->EnableWindow(bEnable);

	// add columns to display
	m_list.InsertColumn(0,_T("Tabelle"),LVCFMT_LEFT,295,-1);
	m_list.InsertColumn(1,_T("Schema"),LVCFMT_LEFT,55,1);

	
	FetchTableInfo();

	// traverse the table recordset
	// displaying the table information

	//m_pTableset->MoveFirst();
	while (!m_pTableset->IsEOF())
	{
		int newitem = m_list.InsertItem(0,
			m_pTableset->m_strTableName);
		ASSERT(m_list.SetItem(newitem,1,LVIF_TEXT,
			m_pTableset->m_strTableOwner,0,0,0,0));
		m_pTableset->MoveNext();
	}
	m_list.SortItemsEx(&CUtil::listctrl_compare_alphabetic, (LPARAM)&m_list);
	int i=0;

	{ // Artikel
		for(i=0; i<=MAX_SUBARTIKEL_ATTRIB;++i) {
			m_zuansicht1.AddString(
				mysubcat->subcat[i].description
				+ " = " + mysubcat->subcat[i].name
			);
		} 
		// Benutzerdef. Felder
		POSITION pos = mysubcat->subcat_extra_attribs.GetHeadPosition();
		while (pos) {
			od_selected_attrib* pAttr = mysubcat->subcat_extra_attribs.GetAt(pos);
			m_zuansicht1.AddString(pAttr->description + " = " + pAttr->name);
			mysubcat->subcat_extra_attribs.GetNext(pos);
		}
	}

	{ // Seiten
		for(i=0; i<=MAX_SUBPAGES_ATTRIB;++i) {
			m_zuansicht_pages.AddString(
				mysubcat->subcat_pages[i].description
				+ " = " + mysubcat->subcat_pages[i].name
			);
		} 
	}
	// Benutzerdef. Felder
	POSITION pos = mysubcat->subcat_page_extra_attribs.GetHeadPosition();
	while (pos) {
		od_selected_attrib* pAttr = mysubcat->subcat_page_extra_attribs.GetAt(pos);
		m_zuansicht1.AddString(pAttr->description + " = " + pAttr->name);
		mysubcat->subcat_page_extra_attribs.GetNext(pos);
	}

	if (mydoc->auto_import) OnStart();
	
	return TRUE;  // return TRUE  unless you set the focus to a control
}

CStringList* od_tabselect_subcat::FetchColumnInfo(LPCSTR lpszName, BOOLEAN refresh)
{
	CStringList *cols;
	if (lpszName  == m_subcattab) {
		cols = &m_subcattabcols;
	}
	if (lpszName  == m_subcattab_pages) {
		cols = &m_subcattab_pagescols;
	}
	if (cols->IsEmpty()) {
		if (m_pColumnset)
		{
			if (m_pColumnset->IsOpen())
				m_pColumnset->Close();
			delete m_pColumnset;
			m_pColumnset = 0;
		}
		m_pColumnset = new CColumns(&m_Database);
		m_pColumnset->Open(NULL,NULL,lpszName,NULL,CRecordset::forwardOnly);
		while (!m_pColumnset->IsEOF())
		{
			cols->AddTail(m_pColumnset->m_strColumnName);
			m_pColumnset->MoveNext();
		}
	}
	return cols;
}



void od_tabselect_subcat::OnToUserRec() 
{
	char tabname[128];
	
	int index = m_list.GetNextItem(-1,LVNI_FOCUSED);
	if (index >= 0) {
		m_list.GetItemText(index,0,tabname,127);
		m_subcattab = tabname;
		if (!m_subcattab.GetLength())	GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(false);
		else GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(true);
		UpdateData(FALSE);
	}

}

void od_tabselect_subcat::OnToUserRec2() 
{
	m_subcattab = "";
	if (!m_subcattab.GetLength())	GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(true);
	UpdateData(FALSE);
}


void od_tabselect_subcat::OnZuoUserRec() 
{
	CStringList col;
	CObList  selcol;

	// alle Spalten eintragen
	col.AddTail(FetchColumnInfo(m_subcattab,true));	// alle Spalten eintragen

	// Feste Daten
	od_selected_attrib_list work;
	for(int i=0; i<=MAX_SUBARTIKEL_ATTRIB;++i) {
			od_selected_attrib* p = new od_selected_attrib;
			p->name = mysubcat->subcat[i].name;
			p->description = mysubcat->subcat[i].description;
			work.AddTail(p);
	} 

	// Benutzerdefinierte Felder
	{
		POSITION pos = mysubcat->subcat_extra_attribs.GetHeadPosition();
		while (pos) {
			od_selected_attrib* pAttr = mysubcat->subcat_extra_attribs.GetAt(pos);
			od_selected_attrib* pWorkingCopy = new od_selected_attrib;
			pWorkingCopy->name = pAttr->name;
			pWorkingCopy->description = pAttr->description;
			work.AddTail(pWorkingCopy);
			mysubcat->subcat_extra_attribs.GetNext(pos);
		}
	}

	//od_tabattrib_art dlg(&col,my_artikel,MAX_SUBARTIKEL_ATTRIB);
	//dlg.Caption = "Attribute für Subkatalog aus Tabelle zuordnen";
	od_tabattrib_mapping dlg("Attribute für Subkatalog aus Tabelle zuordnen", &col, &work);

	if (dlg.DoModal() == IDOK) {
		m_zuansicht1.ResetContent();

		// Feste Daten
		POSITION pos = work.GetHeadPosition();
		for(int i=0; i<=MAX_SUBARTIKEL_ATTRIB;++i) {
			od_selected_attrib* p = work.GetAt(pos);
			if (p->name != mysubcat->subcat[i].name) pISTOOLDOC->SetModifiedFlag();
			mysubcat->subcat[i].name = p->name;
			m_zuansicht1.AddString(
				mysubcat->subcat[i].description
				+ " = " + mysubcat->subcat[i].name
			);
			delete p;
			work.GetNext(pos);
		}

		{ // Benutzerdef. Felder
			POSITION pos_save = mysubcat->subcat_extra_attribs.GetHeadPosition();
			while (pos_save) {
				od_selected_attrib* pAttr = mysubcat->subcat_extra_attribs.GetAt(pos_save);
				od_selected_attrib* pWork = work.GetAt(pos);
				if (pWork->name != pAttr->name) pISTOOLDOC->SetModifiedFlag();
				pAttr->name = pWork->name;
				pAttr->description = pWork->description;
				m_zuansicht1.AddString(pAttr->description + " = " + pAttr->name);
				delete pWork;
				work.GetNext(pos);
				mysubcat->subcat_extra_attribs.GetNext(pos_save);
			}
		}
	}
}

void od_tabselect_subcat::ReadDatabase(CString file) 
{

	CWaitCursor wc;
	CStdioFile* fimp = new CStdioFile(file,
			                           CFile::modeCreate | CFile::modeWrite | CFile::typeText );
	TRY
	{
		if (m_subcattab.GetLength() > 0) {
			CDynamicBulkset rs(&m_Database);
			CString attribs;
			for(int i=0; i<= MAX_SUBARTIKEL_ATTRIB;++i) {
				if (mysubcat->subcat[i].name.GetLength() > 0) {
					if (!IsColumnName(mysubcat->subcat[i].name,m_subcattab)) {
						attribs += mysubcat->subcat[i].name + ",";
					} else {
						attribs += "[" + m_subcattab + "].[" + mysubcat->subcat[i].name + "],";
					}
				} else {attribs += "\'!_!\',";}
			}
			// Benutzerdefinierte Spalten
			POSITION pos_save = mysubcat->subcat_extra_attribs.GetHeadPosition();
			while (pos_save) {
				od_selected_attrib* pAttr = mysubcat->subcat_extra_attribs.GetAt(pos_save);
				if (pAttr->name.GetLength() > 0) {
					if (!IsColumnName(pAttr->name,m_subcattab)) {
						attribs += pAttr->name + ",";
					} else {
						attribs += "[" + m_subcattab + "].[" + pAttr->name + "],";
					}
				} else {attribs += "\'!_!\',";}
				mysubcat->subcat_extra_attribs.GetNext(pos_save);
			}
			//letztes Komma durch Leerzeichen ersetzen
			if (attribs.GetLength()) {
				attribs.SetAt(attribs.GetLength() - 1,' ');

				CString strSQL;
				strSQL = _T("SELECT ") + attribs + _T(" FROM [") + m_subcattab + "]";

				// Open the recordset
				rs.Open(CRecordset::forwardOnly, strSQL,
					CRecordset::readOnly | CRecordset::useMultiRowFetch);
				int nFields = rs.GetODBCFieldCount();
				AddColumns(&rs);
//				rs.MoveFirst();
				CString data;
				while(!rs.IsEOF()) {
					data = "scat" + SEP;
					data += FillData(&rs,nFields);
					fimp->WriteString(data + "\n");
					rs.MoveNext();
				}
				rs.Close();
			}
		}

		if (m_subcattab_pages.GetLength() > 0) {
			CDynamicBulkset rs(&m_Database);
			CString attribs;
			for(int i=0; i<= MAX_SUBPAGES_ATTRIB;++i) {
				if (mysubcat->subcat_pages[i].name.GetLength() > 0) {
					if (!IsColumnName(mysubcat->subcat_pages[i].name,m_subcattab)) {
						attribs += mysubcat->subcat_pages[i].name + ",";
					} else {
						attribs += "[" + m_subcattab_pages + "].[" + mysubcat->subcat_pages[i].name + "],";
					}
				} else {attribs += "\'!_!\',";}
			}
			// Benutzerdefinierte Spalten
			POSITION pos_save = mysubcat->subcat_page_extra_attribs.GetHeadPosition();
			while (pos_save) {
				od_selected_attrib* pAttr = mysubcat->subcat_page_extra_attribs.GetAt(pos_save);
				if (pAttr->name.GetLength() > 0) {
					if (!IsColumnName(pAttr->name,m_subcattab)) {
						attribs += pAttr->name + ",";
					} else {
						attribs += "[" + m_subcattab_pages + "].[" + pAttr->name + "],";
					}
				} else {attribs += "\'!_!\',";}
				mysubcat->subcat_page_extra_attribs.GetNext(pos_save);
			}
			//letztes Komma durch Leerzeichen ersetzen
			if (attribs.GetLength()) {
				attribs.SetAt(attribs.GetLength() - 1,' ');

				CString strSQL;
				strSQL = _T("SELECT ") + attribs + _T(" FROM [") + m_subcattab_pages + "]";

				// Open the recordset
				rs.Open(CRecordset::forwardOnly, strSQL,
					CRecordset::readOnly | CRecordset::useMultiRowFetch);
				int nFields = rs.GetODBCFieldCount();
				AddColumns(&rs);
//				rs.MoveFirst();
				CString data;
				while(!rs.IsEOF()) {
					data = "scatpg" + SEP;
					data += FillData(&rs,nFields);
					fimp->WriteString(data + "\n");
					rs.MoveNext();
				}
				rs.Close();
			}
		}

	}
	CATCH( CException, e )
	{
        TCHAR    szCause[255];
		CString strFormatted;
        e->GetErrorMessage(szCause, 255);
        strFormatted = _T("Fehler beim Import aus Datenbank: ");
        strFormatted += szCause;
		CString strHinweis = STRDBHINWEIS;
		AfxMessageBox(strFormatted + strHinweis,MB_ICONEXCLAMATION);
	}
	END_CATCH	

	fimp->Close();
	delete fimp;
}

BOOL od_tabselect_subcat::FetchTableInfo()
{
	m_pTableset = new CTables(&m_Database);

	// Must use char array for ODBC interface
	// (can simply hard code max size)
	char lpszType[64];

	strcpy_s(lpszType, "'TABLE','VIEW'");
	if (!m_pTableset->Open(NULL,NULL,NULL,lpszType,CRecordset::forwardOnly))
	{
		delete m_pTableset;
		m_pTableset = NULL;
		m_Database.Close();
		return FALSE;
	}
	
	return TRUE;
}

BOOL od_tabselect_subcat::IsColumnName(CString Name, CString Table) {
	// alle Spalten eintragen
	//m_pColumnset->MoveFirst();
	CStringList *cols  = FetchColumnInfo(Table,false);
	POSITION p = cols->GetHeadPosition();
	while (p) {
		CString colname = cols->GetAt(p);
		colname.TrimLeft();
		colname.TrimRight();
		if (Name == colname) {
			return true;
		}
		cols->GetNext(p);
	}
	return false;
}

void od_tabselect_subcat::AddColumns(CDynamicBulkset* rs)
{
	ASSERT(rs->IsOpen());

	// declare a CODBCFieldInfo structure and get a count
	// of the number of columns in the database
	CODBCFieldInfo info;
	int nColumns = rs->GetODBCFieldCount();

	// for each column, retrieve the field name and
	// insert the field name in the header
/*	for (int nNum = 0; nNum < nColumns; nNum++)
	{
		rs->GetODBCFieldInfo(nNum, info);
		out += info.m_strName + "\r\n";
	} */
}




CString od_tabselect_subcat::FillData(CDynamicBulkset* rs,int nFields)
{

	long* rgLength;
	LPSTR rgData;
	CString result;

	// Need to use this to convert LPSTR to UNICODE
	CString strData;

	// Display 1 rowset of data by field
	for (int nField = 0; nField < nFields; nField++)
	{
		// set up the correct data and length arrays
		rgData = (LPSTR)rs->m_ppvData[nField];
		rgLength = (long*)rs->m_ppvLengths[nField];
		int nStatus = rs->GetRowStatus(1);

		/*
		// Get the string to display
		if (nStatus == SQL_ROW_DELETED) ;
			//pISTOOLDOC->m_shop.myMsgBox("SQL_ROW_DELETED Wert:" +  strData);	
		else if (nStatus == SQL_ROW_NOROW) ; 
			// Shouldn't get this since rows fetched is checked
			//pISTOOLDOC->m_shop.myMsgBox("NO_ROW Wert:" +  strData);	
		else if (rgLength[0] == SQL_NULL_DATA)
				strData = _T("");
		*/

		if (rgLength[0] == SQL_NULL_DATA) strData = _T("");
		else strData = &rgData[0];

		strData.TrimRight();
		result += strData;
		if (strData != SEP) { //falls schon leeres Feld kein SEP einfügen
			// beim letzten kein SEP anhängen
			if (nField !=  (nFields - 1))
				result += SEP;
		}

	}
	result = rs->convert(result,m_izu);

	return result;
}

int od_tabselect_subcat::DoModal() 
{
	if (CUtil::OpenImportDatabase(m_Database,m_db_name)) {
		return CDialog::DoModal();
	} else {
		return IDABORT; 
	}
}


void od_tabselect_subcat::OnOk() 
{
	UpdateData();
	OnOK();
}

void od_tabselect_subcat::OnStart() 
{

	UpdateData();

	CString file = mydoc->m_shop.m_Catalog + "\\_import-subcat.dbs";
	ReadDatabase(file);

	CDoImport di(mydoc);
	// testen

	int imp = di.TestFile(file,SEP,CDoImport::IMPORT_UPDATE);

	// TestFile ergab Fehler, oder es werden keine SC-Seiten UND keine SC-Artikel importiert
	if ((!imp) || 
		!((imp & IMP_SCAT) || (imp & IMP_SCATPG))) {
		OnCancel();
		return;
	}

	/* "Vorarbeiten" */
	// Artikel
	if (imp & IMP_SCAT) {
		switch(m_radio) {
			case 0: //ausblenden
				di.HideSCat(file,SEP);
				break;
			case 1: //übernehmen
				di.CloneSCat();
				break;
			case 2: //aktualisieren
				// Hier passiert nichts
				break;
			default: 
				AfxMessageBox("Subkatalogartikel: Keine Option ausgewählt",MB_ICONEXCLAMATION);
				return;
		}
	}

	// Seiten
	if (imp & IMP_SCATPG) {
		switch(m_radio_pages) {
			case 0: //ausblenden
				di.HideSCatPages(file, SEP);
				break;
			case 1: //aktualisieren
				//hier passiert nichts
				break;
			default:
				AfxMessageBox("Subkatalogseiten: Keine Option ausgewählt",MB_ICONEXCLAMATION);
				return;
		}
	}

	// Jetzt den Import durchführen
	if (0 == di.Import(file,SEP,CDoImport::IMPORT_UPDATE)) {
		OnCancel();
		return;
	}

	UpdateData();
	EndDialog(IDIMPORT_DONE);
}

void od_tabselect_subcat::OnBnClickedConvert()
{
	COD_convert dlg(m_izu);
	if (IDOK==dlg.DoModal()) {
		m_izu = dlg.mode;
	}
}

void od_tabselect_subcat::OnBnClickedTouserrec3()
{
	char tabname[128];
	
	int index = m_list.GetNextItem(-1,LVNI_FOCUSED);
	if (index >= 0) {
		m_list.GetItemText(index,0,tabname,127);
		m_subcattab_pages = tabname;
		if (!m_subcattab_pages.GetLength())	GetDlgItem(IDC_ZUO_USERREC2)->EnableWindow(false);
		else GetDlgItem(IDC_ZUO_USERREC2)->EnableWindow(true);
		UpdateData(FALSE);
	}
}

void od_tabselect_subcat::OnBnClickedTouserrec4()
{
	m_subcattab_pages = "";
	GetDlgItem(IDC_ZUO_USERREC2)->EnableWindow(false);
	UpdateData(FALSE);
}

void od_tabselect_subcat::OnBnClickedZuoUserrec2()
{
	CStringList col;
	CObList  selcol;

	// alle Spalten eintragen
	col.AddTail(FetchColumnInfo(m_subcattab_pages,true));


	// Feste Daten
	od_selected_attrib_list work;
	for(int i=0; i<=MAX_SUBPAGES_ATTRIB;++i) {
		od_selected_attrib* p = new od_selected_attrib;
		p->name = mysubcat->subcat_pages[i].name;
		p->description = mysubcat->subcat_pages[i].description;
		work.AddTail(p);
	} 
	{ // Benutzerdefinierte Felder
		POSITION pos = mysubcat->subcat_page_extra_attribs.GetHeadPosition();
		while (pos) {
			od_selected_attrib* pAttr = mysubcat->subcat_page_extra_attribs.GetAt(pos);
			od_selected_attrib* pWorkingCopy = new od_selected_attrib;
			pWorkingCopy->name = pAttr->name;
			pWorkingCopy->description = pAttr->description;
			work.AddTail(pWorkingCopy);
			mysubcat->subcat_extra_attribs.GetNext(pos);
		}
	}

	od_tabattrib_mapping dlg("Attribute für Subkatalog Seiten aus Tabelle zuordnen", &col, &work);

	if (dlg.DoModal() == IDOK) {
		m_zuansicht_pages.ResetContent();

		
		POSITION pos = work.GetHeadPosition();
		for(int i=0; i<= MAX_SUBPAGES_ATTRIB;++i) {
			od_selected_attrib* p = work.GetAt(pos);
			if (p->name != mysubcat->subcat_pages[i].name) pISTOOLDOC->SetModifiedFlag();
			mysubcat->subcat_pages[i].name = p->name;
			m_zuansicht_pages.AddString(
				mysubcat->subcat_pages[i].description
				+ " = " + mysubcat->subcat_pages[i].name
			);
			delete p;
			work.GetNext(pos);
		}
		{ // Benutzerdefinierte Felder
			POSITION pos_save = mysubcat->subcat_page_extra_attribs.GetHeadPosition();
			while (pos_save) {
				od_selected_attrib* pAttr = mysubcat->subcat_page_extra_attribs.GetAt(pos_save);
				od_selected_attrib* pWork = work.GetAt(pos);
				if (pWork->name != pAttr->name) pISTOOLDOC->SetModifiedFlag();
				pAttr->name = pWork->name;
				pAttr->description = pWork->description;
				m_zuansicht1.AddString(pAttr->description + " = " + pAttr->name);
				delete pWork;
				work.GetNext(pos);
				mysubcat->subcat_page_extra_attribs.GetNext(pos_save);
			}
		}
	}
}
