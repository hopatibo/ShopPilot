// od_tabselect_order_order.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"

#include "od_catsets.h"
#include "od_Bulkset.h"
#include "catobj.h"
#include "catattrib.h"
#include "doimport.h"
#include "istooldoc.h"
#include "shop.h"
#include "util.h"
#include ".\od_tabselect_order.h"
#include "od_tabattrib_mapping.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// od_tabselect_order dialog




od_tabselect_order::od_tabselect_order(CIstoolDoc *doc, CWnd* pParent /*=NULL*/)
	: CDialog(od_tabselect_order::IDD, pParent)
{
	//{{AFX_DATA_INIT(od_tabselect_order)
	m_order = _T("");
	m_opos = _T("");
	m_loeschen = FALSE;
	//}}AFX_DATA_INIT
	m_pColumnset = NULL;
	mydoc = doc;
}


void od_tabselect_order::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(od_tabselect_order)
	DDX_Control(pDX, IDC_ZUANSICHT_ORDER, m_zuansicht_order);
	DDX_Control(pDX, IDC_ZUANSICHT_OPOS, m_zuansicht_opos);
	DDX_Control(pDX, IDC_LIST1, m_list);
	DDX_Radio(pDX, IDC_RADIO, m_radio);
	DDX_Text(pDX, IDC_ORDER, m_order);
	DDX_Text(pDX, IDC_OPOS, m_opos);
	DDX_Text(pDX, IDC_DATENQUELLE_ANZ, m_db_name);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(od_tabselect_order, CDialog)
	//{{AFX_MSG_MAP(od_tabselect_order)
	ON_BN_CLICKED(IDC_TOORDER, OnToOrder)
	ON_BN_CLICKED(IDC_TOOPOS, OnToOpos)
	ON_BN_CLICKED(IDC_TOORDER2, OnToOrder2)
	ON_BN_CLICKED(IDC_TOOPOS2, OnToOpos2)
	ON_BN_CLICKED(IDC_ZUO_ORDER, OnZuoOrder)
	ON_BN_CLICKED(IDC_ZUO_OPOS, OnZuoOpos)
	ON_BN_CLICKED(ID_START, OnStart)
	ON_BN_CLICKED(IDOK, OnOk)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_CONVERT, OnBnClickedConvert)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// od_tabselect_order message handlers

BOOL od_tabselect_order::OnInitDialog()
{
	CDialog::OnInitDialog();

	zuord.LoadBitmap(IDB_ZUWEISEN);
	loesch.LoadBitmap(IDB_LOESCHEN);

	((CButton*) GetDlgItem(IDC_TOORDER))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_TOORDER2))->SetBitmap(HBITMAP(loesch));

	((CButton*) GetDlgItem(IDC_TOOPOS))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_TOOPOS2))->SetBitmap(HBITMAP(loesch));

	// Alles löschen
	m_list.DeleteAllItems();
	while (m_list.DeleteColumn(0));

	if (!m_order.GetLength())	GetDlgItem(IDC_ZUO_ORDER)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_ORDER)->EnableWindow(true);

	if (!m_opos.GetLength())	GetDlgItem(IDC_ZUO_OPOS)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_OPOS)->EnableWindow(true);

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

	for(i=0; i<=MAX_ORDERREC_ATTRIB;++i) {
		m_zuansicht_order.AddString(
			mydoc->m_shop.orderrec[i].description
			+ " = " + mydoc->m_shop.orderrec[i].name
		);
	} 
	// Benutzerdef. Felder
	POSITION pos = COrderItem::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* an = COrderItem::extra_attrib_name.GetAt(pos);
		if (an->name && (an->datatype < CCatAttribName::BDD_MAX))
			m_zuansicht_order.AddString(an->name + " = " + an->extname);
		COrderItem::extra_attrib_name.GetNext(pos);
	}
	
	for( i=0; i<=MAX_OPOSREC_ATTRIB;++i) {
		m_zuansicht_opos.AddString(
			mydoc->m_shop.oposrec[i].description
			+ " = " + mydoc->m_shop.oposrec[i].name
		);
	} 
	// Benutzerdef. Felder
	pos = COrderList::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* an = COrderList::extra_attrib_name.GetAt(pos);
		if (an->name && (an->datatype < CCatAttribName::BDD_MAX))
			m_zuansicht_opos.AddString(an->name + " = " + an->extname);
		COrderList::extra_attrib_name.GetNext(pos);
	}

	UpdateData(FALSE);

	if (mydoc->auto_import) OnStart();

	return TRUE;  // return TRUE  unless you set the focus to a control
}



BOOL od_tabselect_order::FetchTableInfo()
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


CStringList* od_tabselect_order::FetchColumnInfo(LPCSTR lpszName, BOOLEAN refresh)
{
	CStringList *cols;
	if (lpszName == m_order) {
		cols = &m_ordercols;
	}
	if (lpszName == m_opos) {
		cols = &m_oposcols;
	}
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


BOOL od_tabselect_order::IsColumnName(CString Name, CString Table) {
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


void od_tabselect_order::OnToOrder() 
{
	char tabname[128];
	
	int index = m_list.GetNextItem(-1,LVNI_FOCUSED);
	if (index >= 0) {
		m_list.GetItemText(index,0,tabname,127);
		m_order = tabname;
		if (!m_order.GetLength())	GetDlgItem(IDC_ZUO_ORDER)->EnableWindow(false);
		else GetDlgItem(IDC_ZUO_ORDER)->EnableWindow(true);
		UpdateData(FALSE);
	}

}

void od_tabselect_order::OnToOpos() 
{
	char tabname[128];
	
	int index = m_list.GetNextItem(-1,LVNI_FOCUSED);
	if (index >= 0) {
		m_list.GetItemText(index,0,tabname,127);
		m_opos = tabname;
		if (!m_opos.GetLength())	GetDlgItem(IDC_ZUO_OPOS)->EnableWindow(false);
		else GetDlgItem(IDC_ZUO_OPOS)->EnableWindow(true);
		UpdateData(FALSE);
	}

}


void od_tabselect_order::OnToOrder2() 
{
	m_order = "";
	if (!m_order.GetLength())	GetDlgItem(IDC_ZUO_ORDER)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_ORDER)->EnableWindow(true);
	UpdateData(FALSE);
}

void od_tabselect_order::OnToOpos2() 
{
	m_opos = "";
	if (!m_opos.GetLength())	GetDlgItem(IDC_ZUO_OPOS)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_OPOS)->EnableWindow(true);
	UpdateData(FALSE);
}

void od_tabselect_order::OnZuoOpos() 
{
	CObList selcol;
	CStringList	col;
	// alle Spalten eintragen
	col.AddTail(FetchColumnInfo(m_opos,true));

	od_selected_attrib_list work;
	// Feste Daten
	for(int i=0; i<=MAX_OPOSREC_ATTRIB;++i) {
		od_selected_attrib* annew = new od_selected_attrib;
		annew->name = mydoc->m_shop.oposrec[i].name;
		annew->defaultcol = mydoc->m_shop.oposrec[i].defaultcol;
		annew->description = mydoc->m_shop.oposrec[i].description;
		work.AddTail(annew);
	}

	// Benutzerdefinierte Felder
	POSITION pos = COrderList::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* an = COrderList::extra_attrib_name.GetAt(pos);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			od_selected_attrib* annew = new od_selected_attrib;
			annew->description = an->name;
			annew->defaultcol = an->name;
			annew->name = an->extname;
			work.AddTail(annew);
		}
		COrderList::extra_attrib_name.GetNext(pos);
	}

	od_tabattrib_mapping dlg("Attribute Bestellposition aus Tabelle zuordnen", &col, &work);

	if (dlg.DoModal() == IDOK) {
		m_zuansicht_opos.ResetContent();

		// Feste Daten
		for(int i=0; i<=MAX_OPOSREC_ATTRIB;++i) {
			od_selected_attrib* pobj = (od_selected_attrib*)work.RemoveHead();
			mydoc->m_shop.oposrec[i].name = pobj->name;
			m_zuansicht_opos.AddString(
				mydoc->m_shop.oposrec[i].description
				+ " = " + mydoc->m_shop.oposrec[i].name
			);
			delete pobj;
		}

		{ // Benutzerdefinierte Felder
			POSITION pos = COrderList::extra_attrib_name.GetHeadPosition();
			while (pos) {
				CCatAttribName* an = COrderList::extra_attrib_name.GetAt(pos);
				if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
					od_selected_attrib* pobj = (od_selected_attrib*)work.RemoveHead();
					m_zuansicht_opos.AddString(pobj->description + " = " + pobj->name);
					an->extname = pobj->name;
					delete pobj;
				}
				COrderList::extra_attrib_name.GetNext(pos);
			}
		}

	}
}


void od_tabselect_order::OnZuoOrder() 
{
	CStringList col;
	CObList  selcol;

	// alle Spalten eintragen
	col.AddTail(FetchColumnInfo(m_order,true));

	od_selected_attrib_list work;

	// Feste Daten
	for(int i=0; i<=MAX_ORDERREC_ATTRIB;++i) {
		od_selected_attrib* anew = new od_selected_attrib;
		anew->name = mydoc->m_shop.orderrec[i].name;
		anew->defaultcol = mydoc->m_shop.orderrec[i].defaultcol;
		anew->description = mydoc->m_shop.orderrec[i].description;
		work.AddTail(anew);
	} 

	{ // Benutzerdefinierte Felder
		POSITION p = COrderItem::extra_attrib_name.GetHeadPosition();
		int i=0;
		while (p) {
			CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(p);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				od_selected_attrib* anew = new od_selected_attrib;
				anew->name = an->extname;
				anew->defaultcol = an->name;
				anew->description = an->name;
				++i;
				work.AddTail(anew);
			}
			COrderItem::extra_attrib_name.GetNext(p);
		}
	}

	od_tabattrib_mapping dlg("Bestellattribute aus Tabelle zuordnen", &col, &work);

	if (dlg.DoModal() == IDOK) {
		m_zuansicht_order.ResetContent();
		
		// Feste Daten
		for(int i=0; i<=MAX_ORDERREC_ATTRIB;++i) {
			od_selected_attrib* p = (od_selected_attrib*)work.RemoveHead();
			mydoc->m_shop.orderrec[i].name = p->name;
			m_zuansicht_order.AddString(
				mydoc->m_shop.orderrec[i].description
				+ " = " + mydoc->m_shop.orderrec[i].name
			);
			delete p;
		}

		{ // Benutzerdefinierte Felder
			POSITION p = COrderItem::extra_attrib_name.GetHeadPosition();
			int i =0;
			while (p) {
				CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(p);
				if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
					od_selected_attrib* pobj = (od_selected_attrib*)work.RemoveHead();
					m_zuansicht_order.AddString(pobj->description + " = " + pobj->name);
					an->extname=pobj->name;
					++i;
					delete pobj;
				}
				COrderItem::extra_attrib_name.GetNext(p);
			}
		}
	}
}


void od_tabselect_order::ReadDatabase(CString file) 
{

	CWaitCursor wc;
	CStdioFile* fimp = new CStdioFile(file,
			                           CFile::modeCreate | CFile::modeWrite | CFile::typeText );
	TRY
	{
		if (m_order.GetLength() > 0) {
			CDynamicBulkset rs(&m_Database);

			CString attribs;
			for(int i=0; i<= MAX_ORDERREC_ATTRIB;++i) {
				if (mydoc->m_shop.orderrec[i].name.GetLength() > 0) {
					if (!IsColumnName(mydoc->m_shop.orderrec[i].name,m_order)) 
						attribs += mydoc->m_shop.orderrec[i].name + ",";
					else
						attribs += "[" + m_order + "].[" + mydoc->m_shop.orderrec[i].name + "],";
				} else {attribs += "\'!_!\',";}
			}
			// Benutzerdefinierte Spalten
			POSITION p = COrderItem::extra_attrib_name.GetHeadPosition();
			while (p) {
				CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(p);
				if (an->datatype < CCatAttribName::BDD_MAX) {
					if (an->extname.GetLength() > 0) {
						if (!IsColumnName(an->extname,m_order)) 
							attribs += an->extname + ",";
						else
							attribs += "[" + m_order + "].[" + an->extname + "],";
					} else {attribs += "\'!_!\',";}
				}
				COrderItem::extra_attrib_name.GetNext(p);
			}

			//letztes Komma durch Leerzeichen ersetzen
			if (attribs.GetLength()) {
				attribs.SetAt(attribs.GetLength() - 1,' ');

				CString strSQL;
				strSQL = _T("SELECT ") + attribs + _T(" FROM [") + m_order + "]";

				// Open the recordset
				rs.Open(CRecordset::forwardOnly, strSQL,
					CRecordset::readOnly | CRecordset::useMultiRowFetch);

				AddColumns(&rs);
//				rs.MoveFirst(); // forwardOnly
				CString data;
				int nFields = rs.GetODBCFieldCount();
				while(!rs.IsEOF()) {
					data = "ordr" + SEP;
					data += FillData(&rs,nFields);
					fimp->WriteString(data + "\n"); 
					rs.MoveNext();
				}
				rs.Close();
			}
		}

		if (m_opos.GetLength() > 0) {
			CDynamicBulkset rs(&m_Database);

			CString attribs;
			for(int i=0; i<= MAX_OPOSREC_ATTRIB;++i) {
				if (mydoc->m_shop.oposrec[i].name.GetLength() > 0) {
					if (!IsColumnName(mydoc->m_shop.oposrec[i].name,m_opos)) {
						attribs += mydoc->m_shop.oposrec[i].name + ",";
					} else {
						attribs += "[" + m_opos + "].[" + mydoc->m_shop.oposrec[i].name + "],";
					}
				} else {attribs += "\'!_!\',";}
			}
			//letztes Komma durch Leerzeichen ersetzen
			if (attribs.GetLength()) {
				attribs.SetAt(attribs.GetLength() - 1,' ');

				CString strSQL;
				strSQL = _T("SELECT ") + attribs + _T(" FROM [") + m_opos + "]";

				// Open the recordset
				rs.Open(CRecordset::forwardOnly, strSQL,
					CRecordset::readOnly | CRecordset::useMultiRowFetch);
				int nFields = rs.GetODBCFieldCount();
				AddColumns(&rs);
//				rs.MoveFirst();
				CString data;
				while(!rs.IsEOF()) {
					data = "opos" + SEP;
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


void od_tabselect_order::AddColumns(CDynamicBulkset* rs)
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



// für Listen und Seiten
CString od_tabselect_order::FillData(CDynamicBulkset* rs,int nFields)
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

// für Auftrag
int od_tabselect_order::DoModal() 
{
	if (CUtil::OpenImportDatabase(m_Database,m_db_name)) {
		return CDialog::DoModal();
	} else {
		return IDABORT; 
	}
}

void od_tabselect_order::OnOk() 
{
	UpdateData();
	OnOK();
}

void od_tabselect_order::OnStart() 
{
	CString file = mydoc->m_shop.m_Catalog + "\\_import-temp.dbs";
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
			if (0 == di.Import(file,SEP,CDoImport::IMPORT_UPDATE,m_loeschen)) {
				OnCancel();
				return;
			}
			break;

		case 0: //neu anlegen
			CString notification;

			notification += " BESTELLUNGEN BESTELLPOSITIONEN ";

			if (!mydoc->auto_import) {
				if (IDNO == AfxMessageBox("Diese Funktion löscht Daten ("\
+ notification + ") und importiert sie erneut.\n" +
(CString)"Für die Aktualisierung der Daten sollten Sie die Funktion \"Aktualisieren\" wählen.\n" +
(CString)"Sind Sie sicher, dass Sie fortfahren wollen ?",MB_YESNO|MB_ICONQUESTION)) return;
			} else {
				mydoc->m_shop.myMsgBox("deleting data ("+notification+")");
			}
		    di.DeleteOrders();
			if (0 == di.Import(file,SEP)) {
				OnCancel();
				return;
			}
			break;
	}	
	UpdateData();
	EndDialog(IDIMPORT_DONE);
}

void od_tabselect_order::OnBnClickedConvert()
{
	COD_convert dlg(m_izu);
	if (IDOK==dlg.DoModal()) {
		m_izu = dlg.mode;
	}
}
