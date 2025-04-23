// od_tabselect_user.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"

#include "od_catsets.h"
#include "od_Bulkset.h"
#include "doimport.h"
#include "istooldoc.h"
#include "shop.h"
#include "catattrib.h"
#include "util.h"
#include ".\od_tabselect_user.h"
#include "od_tabattrib_mapping.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// od_tabselect_user dialog




od_tabselect_user::od_tabselect_user(CIstoolDoc *doc, CWnd* pParent /*=NULL*/)
	: CDialog(od_tabselect_user::IDD, pParent)
{
	//{{AFX_DATA_INIT(od_tabselect_user)
	m_userrec = _T("");
	//}}AFX_DATA_INIT
	m_pColumnset = NULL;
	mydoc = doc;
}


void od_tabselect_user::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(od_tabselect_user)
	DDX_Control(pDX, IDC_ZUANSICHT1, m_zuansicht1);
	DDX_Control(pDX, IDC_LIST1, m_list);
	DDX_Radio(pDX, IDC_RADIO, m_radio);
	DDX_Text(pDX, IDC_DATENQUELLE_ANZ, m_db_name);
	DDX_Text(pDX, IDC_USERREC, m_userrec);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(od_tabselect_user, CDialog)
	//{{AFX_MSG_MAP(od_tabselect_user)
	ON_BN_CLICKED(IDC_TOUSERREC, OnToUserRec)
	ON_BN_CLICKED(IDC_TOUSERREC2, OnToUserRec2)
	ON_BN_CLICKED(IDC_ZUO_USERREC, OnZuoUserRec)
	ON_BN_CLICKED(ID_START, OnStart)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_CONVERT, OnBnClickedConvert)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// od_tabselect_user message handlers

BOOL od_tabselect_user::OnInitDialog()
{
	CDialog::OnInitDialog();


	zuord.LoadBitmap(IDB_ZUWEISEN);
	loesch.LoadBitmap(IDB_LOESCHEN);

	((CButton*) GetDlgItem(IDC_TOUSERREC))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_TOUSERREC2))->SetBitmap(HBITMAP(loesch));

	// Alles löschen
	m_list.DeleteAllItems();
	while (m_list.DeleteColumn(0));

	if (!m_userrec.GetLength())	GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(true);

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

	for(i=0; i<=MAX_USERREC_ATTRIB;++i) {
		m_zuansicht1.AddString(
			mydoc->m_shop.userrec[i].description
			+ " = " + mydoc->m_shop.userrec[i].name
		);
	} 
	// Benutzerdef. Felder
	POSITION pos = CUserData::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* an = CUserData::extra_attrib_name.GetAt(pos);
		if (an->name && (an->datatype < CCatAttribName::BDD_MAX))
			m_zuansicht1.AddString(an->name + " = " + an->extname);
		CUserData::extra_attrib_name.GetNext(pos);
	}
	
	if (mydoc->auto_import) OnStart();

	return TRUE;  // return TRUE  unless you set the focus to a control
}


BOOL od_tabselect_user::FetchTableInfo()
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


CStringList* od_tabselect_user::FetchColumnInfo(LPCSTR lpszName, BOOLEAN refresh)
{
	CStringList *cols;
	cols = &m_userreccols;
	if (refresh) {
		cols->RemoveAll();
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

BOOL od_tabselect_user::IsColumnName(CString Name, CString Table) {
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



void od_tabselect_user::OnToUserRec() 
{
	char tabname[128];
	
	int index = m_list.GetNextItem(-1,LVNI_FOCUSED);
	if (index >= 0) {
		m_list.GetItemText(index,0,tabname,127);
		m_userrec = tabname;
		if (!m_userrec.GetLength())	GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(false);
		else GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(true);
		UpdateData(FALSE);
	}

}

void od_tabselect_user::OnToUserRec2() 
{
	m_userrec = "";
	if (!m_userrec.GetLength())	GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(true);
	UpdateData(FALSE);
}


void od_tabselect_user::OnZuoUserRec() 
{
	CStringList col;
	CObList  selcol;

	// alle Spalten eintragen
	col.AddTail(FetchColumnInfo(m_userrec,true));

	//m_pColumnset->MoveFirst();
	while (!m_pColumnset->IsEOF())
	{
		col.AddTail(m_pColumnset->m_strColumnName);
		m_pColumnset->MoveNext();
	}

	od_selected_attrib_list work;

	// Feste Daten
	for(int i=0; i<=MAX_USERREC_ATTRIB;++i) {
		od_selected_attrib* anew = new od_selected_attrib;
		anew->name = mydoc->m_shop.userrec[i].name;
		anew->defaultcol = mydoc->m_shop.userrec[i].defaultcol;
		anew->description = mydoc->m_shop.userrec[i].description;
		work.AddTail(anew);
	}

	{ // Benutzerdefinierte Felder
		POSITION p = CUserData::extra_attrib_name.GetHeadPosition();
		int i=0;
		while (p) {
			CCatAttribName *an = CUserData::extra_attrib_name.GetAt(p);
			if (an->datatype < CCatAttribName::BDD_MAX) {
				od_selected_attrib* anew = new od_selected_attrib;
				anew->name = an->extname;
				anew->defaultcol = an->name;
				anew->description = an->name;
				work.AddTail(anew);
				++i;
			}
			CUserData::extra_attrib_name.GetNext(p);
		}
	}

	od_tabattrib_mapping dlg("Kundenattribute aus Tabelle zuordnen", &col, &work);

	if (dlg.DoModal() == IDOK) {
		m_zuansicht1.ResetContent();
		
		// Feste Daten
		for(int i=0; i<=MAX_USERREC_ATTRIB;++i) {
			od_selected_attrib* pobj = (od_selected_attrib*)work.RemoveHead();
			mydoc->m_shop.userrec[i].name = pobj->name;
			m_zuansicht1.AddString(
				mydoc->m_shop.userrec[i].description
				+ " = " + mydoc->m_shop.userrec[i].name
			);
			delete pobj;
		}

		{ // Benutzerdefinierte Felder
			POSITION p = CUserData::extra_attrib_name.GetHeadPosition();
			int i =0;
			while (p) {
				CCatAttribName *an = CUserData::extra_attrib_name.GetAt(p);
				if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
					od_selected_attrib* pobj = (od_selected_attrib*)work.RemoveHead();
					m_zuansicht1.AddString(pobj->description + " = " + pobj->name);
					an->extname=pobj->name;
					++i;
					delete pobj;
				}
				CUserData::extra_attrib_name.GetNext(p);
			}
		}
	}
}

void od_tabselect_user::ReadDatabase(CString file) 
{

	CWaitCursor wc;
	CStdioFile* fimp = new CStdioFile(file,
			                           CFile::modeCreate | CFile::modeWrite | CFile::typeText );
	TRY
	{
		if (m_userrec.GetLength() > 0) {
			CDynamicBulkset rs(&m_Database);
			CString attribs;
			for(int i=0; i<= MAX_USERREC_ATTRIB;++i) {
				if (mydoc->m_shop.userrec[i].name.GetLength() > 0) {
					if (!IsColumnName(mydoc->m_shop.userrec[i].name,m_userrec)) {
						attribs += mydoc->m_shop.userrec[i].name + ",";
					} else {
						attribs += "[" + m_userrec + "].[" + mydoc->m_shop.userrec[i].name + "],";
					}
				} else {attribs += "\'!_!\',";}
			}
			// Benutzerdefinierte Spalten
			POSITION p = CUserData::extra_attrib_name.GetHeadPosition();
			while (p) {
				CCatAttribName *an = CUserData::extra_attrib_name.GetAt(p);
				if  (an->datatype < CCatAttribName::BDD_MAX) {
					if (an->extname.GetLength() > 0) {
						if (!IsColumnName(an->extname,m_userrec)) {
							attribs += an->extname + ",";
						} else {
							attribs += "[" + m_userrec + "].[" + an->extname + "],";
						}
					} else {attribs += "\'!_!\',";}
				}
				CUserData::extra_attrib_name.GetNext(p);
			}
			//letztes Komma durch Leerzeichen ersetzen
			if (attribs.GetLength()) {
				attribs.SetAt(attribs.GetLength() - 1,' ');

				CString strSQL;
				strSQL = _T("SELECT ") + attribs + _T(" FROM [") + m_userrec + "]";

				// Open the recordset
				rs.Open(CRecordset::forwardOnly, strSQL,
					CRecordset::readOnly | CRecordset::useMultiRowFetch);
				int nFields = rs.GetODBCFieldCount();
				AddColumns(&rs);
//				rs.MoveFirst();
				CString data;
				while(!rs.IsEOF()) {
					data = "user" + SEP;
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



void od_tabselect_user::AddColumns(CDynamicBulkset* rs)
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




CString od_tabselect_user::FillData(CDynamicBulkset* rs,int nFields)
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
		if (nStatus == SQL_ROW_DELETED)
				strData = _T("<DELETED>");
		else if (nStatus == SQL_ROW_NOROW)
			// Shouldn't get this since rows fetched is checked
			strData = _T("<NO_ROW>");
		else if (rgLength[0] == SQL_NULL_DATA)
				strData = _T("");
		else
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

int od_tabselect_user::DoModal() 
{
	if (CUtil::OpenImportDatabase(m_Database,m_db_name)) {
		return CDialog::DoModal();
	} else {
		return IDABORT; 
	}
}


void od_tabselect_user::OnStart() 
{
	CString file = mydoc->m_shop.m_Catalog + "\\_import-user.dbs";
	ReadDatabase(file);
	
	UpdateData();
	
	int select_deletable_parts;

	CDoImport di(mydoc);
	if (!(select_deletable_parts=di.TestFile(file,SEP,CDoImport::IMPORT_UPDATE))) {
		OnCancel();
		return;
	}

	switch(m_radio) {
		case 1: //aktualisieren
			if (0 == di.Import(file,SEP,CDoImport::IMPORT_UPDATE)) {
				OnCancel();
				return;
			}
			break;

		case 0: //neu anlegen
			if (!mydoc->auto_import) {
				if (IDNO == AfxMessageBox("Diese Funktion löscht alle Daten und importiert sie erneut.\n" +
			(CString)"Für die Aktualisierung der Daten sollten Sie die Funktion \"Aktualisieren\" wählen.\n" +
			(CString)"Sind Sie sicher, dass Sie fortfahren wollen ?",MB_YESNO|MB_ICONQUESTION)) return;
			} else {
				mydoc->m_shop.myMsgBox("deleting all userdata");
			}
			di.DeleteUserCatalog();
			if (0 == di.Import(file,SEP,CDoImport::IMPORT_UPDATE)) {
				OnCancel();
				return;
			}
			break;
			case 2: //vollständiger Abgleich
			if (0 == di.Import(file,SEP,CDoImport::IMPORT_ADJUST,FALSE,select_deletable_parts)) {
				OnCancel();
				return;
			}
			break;

	
	}	
	EndDialog(IDIMPORT_DONE);
}

void od_tabselect_user::OnBnClickedConvert()
{
	COD_convert dlg(m_izu);
	if (IDOK==dlg.DoModal()) {
		m_izu = dlg.mode;
	}
}
