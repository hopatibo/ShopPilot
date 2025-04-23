// od_tabselect_merch.cpp: Implementierungsdatei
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
#include ".\od_tabselect_merch.h"
#include "od_tabattrib_mapping.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// od_tabselect_merch dialog




od_tabselect_merch::od_tabselect_merch(CIstoolDoc *doc, CWnd* pParent /*=NULL*/)
	: CDialog(od_tabselect_merch::IDD, pParent)
{
	//{{AFX_DATA_INIT(od_tabselect_merch)
	m_merchrec = _T("");
	//}}AFX_DATA_INIT
	m_pColumnset = NULL;
	mydoc = doc;
}


void od_tabselect_merch::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(od_tabselect_merch)
	DDX_Control(pDX, IDC_ZUANSICHT1, m_zuansicht1);
	DDX_Control(pDX, IDC_LIST1, m_list);
	DDX_Radio(pDX, IDC_RADIO, m_radio);
	DDX_Text(pDX, IDC_DATENQUELLE_ANZ, m_db_name);
	DDX_Text(pDX, IDC_USERREC, m_merchrec);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(od_tabselect_merch, CDialog)
	//{{AFX_MSG_MAP(od_tabselect_user)
	ON_BN_CLICKED(IDC_TOUSERREC, OnToMerchRec)
	ON_BN_CLICKED(IDC_TOUSERREC2, OnToMerchRec2)
	ON_BN_CLICKED(IDC_ZUO_USERREC, OnZuoMerchRec)
	ON_BN_CLICKED(ID_START, OnStart)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_CONVERT, OnBnClickedConvert)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// od_tabselect_user message handlers

BOOL od_tabselect_merch::OnInitDialog()
{
	CDialog::OnInitDialog();


	zuord.LoadBitmap(IDB_ZUWEISEN);
	loesch.LoadBitmap(IDB_LOESCHEN);

	((CButton*) GetDlgItem(IDC_TOUSERREC))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_TOUSERREC2))->SetBitmap(HBITMAP(loesch));

	// Alles löschen
	m_list.DeleteAllItems();
	while (m_list.DeleteColumn(0));

	if (!m_merchrec.GetLength())	GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(false);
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

	// Benutzerdef. Felder
	POSITION pos = CHaendlerData::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* an = CHaendlerData::extra_attrib_name.GetAt(pos);
		//if (an->name && (an->datatype < CCatAttribName::BDD_MAX))
			m_zuansicht1.AddString(an->name + " = " + an->extname);
		CHaendlerData::extra_attrib_name.GetNext(pos);
	}
	
	if (mydoc->auto_import) OnStart();

	return TRUE;  // return TRUE  unless you set the focus to a control
}



BOOL od_tabselect_merch::FetchTableInfo()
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


CStringList* od_tabselect_merch::FetchColumnInfo(LPCSTR lpszName, BOOLEAN refresh)
{
	CStringList *cols;
	cols = &m_merchreccols;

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

BOOL od_tabselect_merch::IsColumnName(CString Name, CString Table) {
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

void od_tabselect_merch::OnToMerchRec() 
{
	char tabname[128];
	
	int index = m_list.GetNextItem(-1,LVNI_FOCUSED);
	if (index >= 0) {
		m_list.GetItemText(index,0,tabname,127);
		m_merchrec = tabname;
		if (!m_merchrec.GetLength())	GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(false);
		else GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(true);
		UpdateData(FALSE);
	}

}

void od_tabselect_merch::OnToMerchRec2() 
{
	m_merchrec = "";
	if (!m_merchrec.GetLength())	GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_USERREC)->EnableWindow(true);
	UpdateData(FALSE);
}


void od_tabselect_merch::OnZuoMerchRec() 
{
	CStringList col;
	CObList  selcol;

	// alle Spalten eintragen
	col.AddTail(FetchColumnInfo(m_merchrec,true));

	od_selected_attrib_list work;

	{ // Benutzerdefinierte Felder
		POSITION p = CHaendlerData::extra_attrib_name.GetHeadPosition();
		int i=0;
		while (p) {
			CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(p);
			//if (an->datatype < CCatAttribName::BDD_MAX) {
				od_selected_attrib* anew = new od_selected_attrib;
				anew->name = an->extname;
				anew->defaultcol = CHaendlerData::GetDBColnameByName(an->name);
				anew->description = an->name;
				work.AddTail(anew);
				++i;
			//}
			CHaendlerData::extra_attrib_name.GetNext(p);
		}
	}

	od_tabattrib_mapping dlg("Händlerattribute aus Tabelle zuordnen", &col, &work);

	if (dlg.DoModal() == IDOK) {
		m_zuansicht1.ResetContent();
		

		{ // Benutzerdefinierte Felder
			POSITION p = CHaendlerData::extra_attrib_name.GetHeadPosition();
			int i =0;
			while (p) {
				CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(p);
				//if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
					od_selected_attrib* pobj = (od_selected_attrib*)work.RemoveHead();
					m_zuansicht1.AddString(pobj->description + " = " + pobj->name);
					an->extname=pobj->name;
					++i;
					delete pobj;
				//}
				CHaendlerData::extra_attrib_name.GetNext(p);
			}
		}
	}
}

void od_tabselect_merch::ReadDatabase(CString file) 
{

	CWaitCursor wc;
	CStdioFile* fimp = new CStdioFile(file,
			                           CFile::modeCreate | CFile::modeWrite | CFile::typeText );
	TRY
	{
		if (m_merchrec.GetLength() > 0) {
			CDynamicBulkset rs(&m_Database);
			CString attribs;
			// Benutzerdefinierte Spalten
			POSITION p = CHaendlerData::extra_attrib_name.GetHeadPosition();
			while (p) {
				CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(p);
				//if  (an->datatype < CCatAttribName::BDD_MAX) {
					if (an->extname.GetLength() > 0) {
						if (!IsColumnName(an->extname,m_merchrec)) {
							attribs += an->extname + ",";
						} else {
							attribs += "[" + m_merchrec + "].[" + an->extname + "],";
						}
					} else {attribs += "\'!_!\',";}
				//}
				CHaendlerData::extra_attrib_name.GetNext(p);
			}
			//letztes Komma durch Leerzeichen ersetzen
			if (attribs.GetLength()) {
				attribs.SetAt(attribs.GetLength() - 1,' ');

				CString strSQL;
				strSQL = _T("SELECT ") + attribs + _T(" FROM [") + m_merchrec + "]";

				// Open the recordset
				rs.Open(CRecordset::forwardOnly, strSQL,
					CRecordset::readOnly | CRecordset::useMultiRowFetch);
				int nFields = rs.GetODBCFieldCount();
				AddColumns(&rs);
//				rs.MoveFirst();
				CString data;
				while(!rs.IsEOF()) {
					data = "merch" + SEP;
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




void od_tabselect_merch::AddColumns(CDynamicBulkset* rs)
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




CString od_tabselect_merch::FillData(CDynamicBulkset* rs,int nFields)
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

int od_tabselect_merch::DoModal() 
{
	if (CUtil::OpenImportDatabase(m_Database,m_db_name)) {
		return CDialog::DoModal();
	} else {
		return IDABORT; 
	}
}


void od_tabselect_merch::OnStart() 
{
	CString file = mydoc->m_shop.m_Catalog + "\\_import-merch.dbs";
	ReadDatabase(file);
	
	UpdateData();

	CDoImport di(mydoc);
	if (!di.TestFile(file,SEP,CDoImport::IMPORT_UPDATE)) {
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
				mydoc->m_shop.myMsgBox("deleting all merchdata");
			}
			di.DeleteMerchs();
			if (0 == di.Import(file,SEP,CDoImport::IMPORT_UPDATE)) {
				OnCancel();
				return;
			}
			break;
	
	}	
	EndDialog(IDIMPORT_DONE);
}

void od_tabselect_merch::OnBnClickedConvert()
{
	COD_convert dlg(m_izu);
	if (IDOK==dlg.DoModal()) {
		m_izu = dlg.mode;
	}
}
