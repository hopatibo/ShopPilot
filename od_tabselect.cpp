// od_tabselect.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"

#include "od_catsets.h"
#include "od_Bulkset.h"
#include "catobj.h"
#include "catattrib.h"
#include "doimport.h"
#include "istooldoc.h"
#include "util.h"
#include "shop.h"
#include ".\od_tabselect.h"
#include "od_tabattrib_mapping.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// od_tabselect dialog




od_tabselect::od_tabselect(CIstoolDoc *doc, CWnd* pParent /*=NULL*/)
	: CDialog(od_tabselect::IDD, pParent)
	, m_variantenimport(FALSE)
	, m_nverknpfloeschen(FALSE)
	, m_verknpfauto(FALSE)
	, m_orderbyimport(FALSE)
	, m_addroot(FALSE)
{
	//{{AFX_DATA_INIT(od_tabselect)
	m_art = _T("");
	m_kat = _T("");
	m_lis = _T("");
	m_loeschen = FALSE;
	//}}AFX_DATA_INIT
	m_pColumnset = NULL;
	mydoc = doc;
}


void od_tabselect::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(od_tabselect)
	DDX_Control(pDX, IDC_ZUANSICHT3, m_zuansicht3);
	DDX_Control(pDX, IDC_ZUANSICHT2, m_zuansicht2);
	DDX_Control(pDX, IDC_ZUANSICHT1, m_zuansicht1);
	DDX_Control(pDX, IDC_LIST1, m_list);
	DDX_Radio(pDX, IDC_RADIO, m_radio);
	DDX_Text(pDX, IDC_ART, m_art);
	DDX_Text(pDX, IDC_KAT, m_kat);
	DDX_Text(pDX, IDC_LIST, m_lis);
	DDX_Text(pDX, IDC_DATENQUELLE_ANZ, m_db_name);
	DDX_Check(pDX, IDC_LOESCHEN, m_loeschen);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_VARIANTENIMPORT, m_variantenimport);
	DDX_Check(pDX, IDC_NVERKNPFLOESCHEN, m_nverknpfloeschen);
	DDX_Check(pDX, IDC_VERKNPFAUTO, m_verknpfauto);
	DDX_Check(pDX, IDC_ORDERBYIMPORT, m_orderbyimport);
	DDX_Check(pDX, IDC_ADDROOT, m_addroot);
}

BEGIN_MESSAGE_MAP(od_tabselect, CDialog)
	//{{AFX_MSG_MAP(od_tabselect)
	ON_BN_CLICKED(IDC_TOART, OnToart)
	ON_BN_CLICKED(IDC_TOKAT, OnTokat)
	ON_BN_CLICKED(IDC_TOLIST, OnTolist)
	ON_BN_CLICKED(IDC_TOART2, OnToart2)
	ON_BN_CLICKED(IDC_TOKAT2, OnTokat2)
	ON_BN_CLICKED(IDC_TOLIST2, OnTolist2)
	ON_BN_CLICKED(IDC_ZUO_ART, OnZuoArt)
	ON_BN_CLICKED(IDC_ZUO_KAT, OnZuoKat)
	ON_BN_CLICKED(IDC_ZUO_LIS, OnZuoLis)
	ON_BN_CLICKED(ID_START, OnStart)
	ON_BN_CLICKED(IDOK, OnOk)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_RADIO, OnBnClickedRadio)
	ON_BN_CLICKED(IDC_RADIO2, OnBnClickedRadio)
	ON_BN_CLICKED(IDC_RADIO4, OnBnClickedRadio)
	ON_BN_CLICKED(IDC_CONVERT, OnBnClickedConvert)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// od_tabselect message handlers

BOOL od_tabselect::OnInitDialog()
{
	CDialog::OnInitDialog();

	zuord.LoadBitmap(IDB_ZUWEISEN);
	loesch.LoadBitmap(IDB_LOESCHEN);

	((CButton*) GetDlgItem(IDC_TOART))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_TOART2))->SetBitmap(HBITMAP(loesch));

	((CButton*) GetDlgItem(IDC_TOKAT))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_TOKAT2))->SetBitmap(HBITMAP(loesch));

	((CButton*) GetDlgItem(IDC_TOLIST))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_TOLIST2))->SetBitmap(HBITMAP(loesch));


	// Alles löschen
	m_list.DeleteAllItems();
	while (m_list.DeleteColumn(0));

	if (!m_lis.GetLength())	GetDlgItem(IDC_ZUO_LIS)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_LIS)->EnableWindow(true);

	if (!m_art.GetLength())	GetDlgItem(IDC_ZUO_ART)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_ART)->EnableWindow(true);

	if (!m_kat.GetLength())	GetDlgItem(IDC_ZUO_KAT)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_KAT)->EnableWindow(true);

	// add columns to display
	m_list.InsertColumn(0,_T("Tabelle"),LVCFMT_LEFT,295,-1);
	m_list.InsertColumn(1,_T("Schema"),LVCFMT_LEFT,55,1);

	FetchTableInfo();

	// traverse the table recordset
	// displaying the table information

//	m_pTableset->MoveFirst();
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

	for(i=0; i<=MAX_ARTIKEL_ATTRIB;++i) {
		m_zuansicht2.AddString(
			mydoc->m_shop.artikel[i].description
			+ " = " + mydoc->m_shop.artikel[i].name
		);
	} 
	// Benutzerdef. Felder
	POSITION pos = CItem::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* an = CItem::extra_attrib_name.GetAt(pos);
		if (an->name && (an->datatype < CCatAttribName::BDD_MAX))
			m_zuansicht2.AddString(an->name + " = " + an->extname);
		CItem::extra_attrib_name.GetNext(pos);
	}
	
	for( i=0; i<=MAX_LISTEN_ATTRIB;++i) {
		m_zuansicht3.AddString(
			mydoc->m_shop.listen[i].description
			+ " = " + mydoc->m_shop.listen[i].name
		);
	} 

	for( i=0; i<=MAX_SEITEN_ATTRIB;++i) {
		m_zuansicht1.AddString(
			mydoc->m_shop.seiten[i].description
			+ " = " + mydoc->m_shop.seiten[i].name
		);
	} 
	// Benutzerdef. Felder
	pos = CPage::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* an = CPage::extra_attrib_name.GetAt(pos);
		if (an->name && (an->datatype < CCatAttribName::BDD_MAX))
			m_zuansicht1.AddString(an->name + " = " + an->extname);
		CPage::extra_attrib_name.GetNext(pos);
	}

	if (m_radio == 0) { // Neuimport
		GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
		GetDlgItem(IDC_NVERKNPFLOESCHEN)->EnableWindow(FALSE);
		GetDlgItem(IDC_ORDERBYIMPORT)->EnableWindow(FALSE);
		GetDlgItem(IDC_ADDROOT)->EnableWindow(TRUE);
	}
	if (m_radio == 1) { // hinzufügen und Aktual.
		GetDlgItem(IDC_LOESCHEN)->EnableWindow(TRUE);
		GetDlgItem(IDC_ORDERBYIMPORT)->EnableWindow(TRUE);
		GetDlgItem(IDC_NVERKNPFLOESCHEN)->EnableWindow(TRUE);
		GetDlgItem(IDC_ADDROOT)->EnableWindow(FALSE);
	}
	if (m_radio == 2) { //hinzufügen, Löschen und Aktual.
		GetDlgItem(IDC_NVERKNPFLOESCHEN)->EnableWindow(TRUE);
		GetDlgItem(IDC_ORDERBYIMPORT)->EnableWindow(TRUE);
		GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
		GetDlgItem(IDC_ADDROOT)->EnableWindow(FALSE);
	}

	UpdateData(FALSE);

	if (mydoc->auto_import) OnStart();

	return TRUE;  // return TRUE  unless you set the focus to a control
}

BOOL od_tabselect::FetchTableInfo()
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



CStringList* od_tabselect::FetchColumnInfo(LPCSTR lpszName, BOOLEAN refresh)
{
	CStringList *cols;
	CString var =  CUtil::GetTablePrefix(mydoc) + "SITM";
	if ((lpszName == m_art) || (lpszName == var))  {
		cols = &m_artcols;
	}
	if (lpszName == m_kat) {
		cols = &m_katcols;
	}
	if (lpszName == m_lis) {
		cols = &m_liscols;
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


BOOL od_tabselect::IsColumnName(CString Name, CString Table) {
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




void od_tabselect::OnToart() 
{
	char tabname[128];
	
	int index = m_list.GetNextItem(-1,LVNI_FOCUSED);
	if (index >= 0) {
		m_list.GetItemText(index,0,tabname,127);
		m_art = tabname;
		if (!m_art.GetLength())	GetDlgItem(IDC_ZUO_ART)->EnableWindow(false);
		else GetDlgItem(IDC_ZUO_ART)->EnableWindow(true);
		UpdateData(FALSE);
	}

}

void od_tabselect::OnTokat() 
{
	char tabname[128];
	
	int index = m_list.GetNextItem(-1,LVNI_FOCUSED);
	if (index >= 0) {
		m_list.GetItemText(index,0,tabname,127);
		m_kat = tabname;
		if (!m_kat.GetLength())	GetDlgItem(IDC_ZUO_KAT)->EnableWindow(false);
		else GetDlgItem(IDC_ZUO_KAT)->EnableWindow(true);
		UpdateData(FALSE);
	}

}

void od_tabselect::OnTolist() 
{
	char tabname[128];
	
	int index = m_list.GetNextItem(-1,LVNI_FOCUSED);
	if (index >= 0) {
		m_list.GetItemText(index,0,tabname,127);
		m_lis = tabname;
		if (!m_lis.GetLength())	GetDlgItem(IDC_ZUO_LIS)->EnableWindow(false);
		else GetDlgItem(IDC_ZUO_LIS)->EnableWindow(true);
		UpdateData(FALSE);
	}

}

void od_tabselect::OnToart2() 
{
	UpdateData();
	m_art = "";
	if (!m_art.GetLength())	GetDlgItem(IDC_ZUO_ART)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_ART)->EnableWindow(true);
	UpdateData(FALSE);
}

void od_tabselect::OnTokat2() 
{
	UpdateData();
	m_kat = "";
	if (!m_kat.GetLength())	GetDlgItem(IDC_ZUO_KAT)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_KAT)->EnableWindow(true);
	UpdateData(FALSE);
}

void od_tabselect::OnTolist2() 
{
	UpdateData();
	m_lis = "";
	if (!m_lis.GetLength())	GetDlgItem(IDC_ZUO_LIS)->EnableWindow(false);
	else GetDlgItem(IDC_ZUO_LIS)->EnableWindow(true);
	UpdateData(FALSE);
}

void od_tabselect::OnZuoKat() 
{
	CObList selcol;
	CStringList col;
	// alle Spalten eintragen
	col.AddTail(FetchColumnInfo(m_kat,true));

	od_selected_attrib_list work;
	for(int i=0; i<=MAX_SEITEN_ATTRIB;++i) {
			od_selected_attrib* p = new od_selected_attrib;
			p->name = mydoc->m_shop.seiten[i].name;
			p->defaultcol = mydoc->m_shop.seiten[i].defaultcol;
			p->description = mydoc->m_shop.seiten[i].description;
			work.AddTail(p);
	} 


	{ // Benutzerdefinierte Felder
		POSITION p = CPage::extra_attrib_name.GetHeadPosition();
		int i=0;
		while (p) {
			CCatAttribName *an = CPage::extra_attrib_name.GetAt(p);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				od_selected_attrib* anew = new od_selected_attrib;
				anew->name = an->extname;
				anew->defaultcol = an->name;
				anew->description = an->name;
				++i;
				work.AddTail(anew);
			}
			CPage::extra_attrib_name.GetNext(p);
		}
	}



	od_tabattrib_mapping dlg("Seitenattribute aus Tabelle zuordnen", &col,&work);
	
	if (dlg.DoModal() == IDOK) {
		m_zuansicht1.ResetContent();

		int i = 0; 
		for(int i=0; i<=MAX_SEITEN_ATTRIB;++i) {
			od_selected_attrib* p = (od_selected_attrib*)work.RemoveHead();
			mydoc->m_shop.seiten[i].name = p->name;
			m_zuansicht1.AddString(
				mydoc->m_shop.seiten[i].description
				+ " = " + mydoc->m_shop.seiten[i].name
			);
			delete p;
		}
	}
	{ // Benutzerdefinierte Felder
		POSITION p = CPage::extra_attrib_name.GetHeadPosition();
		while (p) {
			CCatAttribName *an = CPage::extra_attrib_name.GetAt(p);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				od_selected_attrib* pobj = (od_selected_attrib*)work.RemoveHead();
				an->extname=pobj->name;
				m_zuansicht1.AddString(pobj->description + " = " + pobj->name);
				delete pobj;
			}
			CPage::extra_attrib_name.GetNext(p);
		}
	}
}

void od_tabselect::OnZuoArt() 
{
	CStringList col;
	CObList  selcol;

	// alle Spalten eintragen
	col.AddTail(FetchColumnInfo(m_art,true));

	// Feste Daten
	od_selected_attrib_list work;
	for(int i=0; i<=MAX_ARTIKEL_ATTRIB;++i) {
		od_selected_attrib* anew = new od_selected_attrib;
		anew->name = mydoc->m_shop.artikel[i].name;
		anew->defaultcol = mydoc->m_shop.artikel[i].defaultcol;
		anew->description = mydoc->m_shop.artikel[i].description;
		work.AddTail(anew);
	} 

	{ // Benutzerdefinierte Felder
		POSITION p = CItem::extra_attrib_name.GetHeadPosition();
		int i=0;
		while (p) {
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(p);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				od_selected_attrib* anew = new od_selected_attrib;
				anew->name = an->extname;
				anew->defaultcol = an->name;
				anew->description = an->name;
				++i;
				work.AddTail(anew);
			}
			CItem::extra_attrib_name.GetNext(p);
		}
	}

	od_tabattrib_mapping dlg("Artikelattribute aus Tabelle zuordnen", &col, &work);

	if (dlg.DoModal() == IDOK) {
		m_zuansicht2.ResetContent();

		// Feste Daten
		for(int i=0; i<=MAX_ARTIKEL_ATTRIB;++i) {
			od_selected_attrib* pobj = (od_selected_attrib*)work.RemoveHead();
			mydoc->m_shop.artikel[i].name = pobj->name;
			m_zuansicht2.AddString(
				mydoc->m_shop.artikel[i].description
				+ " = " + mydoc->m_shop.artikel[i].name
			);
			delete pobj;
		}

		{ // Benutzerdefinierte Felder
			POSITION p = CItem::extra_attrib_name.GetHeadPosition();
			int i =0;
			while (p) {
				CCatAttribName *an = CItem::extra_attrib_name.GetAt(p);
				if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
					od_selected_attrib* pobj = (od_selected_attrib*)work.RemoveHead();
					an->extname=pobj->name;
					m_zuansicht2.AddString(pobj->description + " = " + pobj->name);
					++i;
					delete pobj;
				}
				CItem::extra_attrib_name.GetNext(p);
			}
		}
	}
}



void od_tabselect::OnZuoLis() 
{
	CStringList col;
	CObList selcol;
	// alle Spalten eintragen
	col.AddTail(FetchColumnInfo(m_lis,true));

	od_selected_attrib_list work;
	for(int i=0; i<=MAX_LISTEN_ATTRIB;++i) {
		od_selected_attrib* p = new od_selected_attrib;
		p->name = mydoc->m_shop.listen[i].name;
		p->defaultcol = mydoc->m_shop.listen[i].defaultcol;
		p->description = mydoc->m_shop.listen[i].description;
		work.AddTail(p);
	} 

	od_tabattrib_mapping dlg("Listenattribute aus Tabelle zuordnen", &col, &work, NULL);
	
	if (dlg.DoModal() == IDOK) {
		m_zuansicht3.ResetContent();
		for(int i=0; i<=MAX_LISTEN_ATTRIB;++i) {
			od_selected_attrib* p = (od_selected_attrib*)work.RemoveHead();
			mydoc->m_shop.listen[i].name = p->name;
			m_zuansicht3.AddString(
				mydoc->m_shop.listen[i].description
				+ " = " + mydoc->m_shop.listen[i].name
			);
			delete p;
		}
	}
}



void od_tabselect::ReadDatabase(CString file) 
{

	CWaitCursor wc;
	CStdioFile* fimp = new CStdioFile(file,
			                           CFile::modeCreate | CFile::modeWrite | CFile::typeText );
	TRY
	{
		if (m_kat.GetLength() > 0) {
			CDynamicBulkset rs(&m_Database);
			CString attribs;
			for(int i=0; i<= MAX_SEITEN_ATTRIB;++i) {
				if (mydoc->m_shop.seiten[i].name.GetLength() > 0) {
					if (!IsColumnName(mydoc->m_shop.seiten[i].name,m_kat)) {
						attribs += mydoc->m_shop.seiten[i].name + ",";
					} else {
						attribs += "[" + m_kat + "].[" + mydoc->m_shop.seiten[i].name + "],";
					}
				} else {attribs += "\'!_!\',";}
			}
			// Benutzerdefinierte Spalten
			POSITION p = CPage::extra_attrib_name.GetHeadPosition();
			while (p) {
				CCatAttribName *an = CPage::extra_attrib_name.GetAt(p);
				if (an->datatype < CCatAttribName::BDD_MAX) {
					if (an->extname.GetLength() > 0) {
						if (!IsColumnName(an->extname,m_kat)) 
							attribs += an->extname + ",";
						else
							attribs += "[" + m_kat + "].[" + an->extname + "],";
					} else {attribs += "\'!_!\',";}
				}
				CPage::extra_attrib_name.GetNext(p);
			}

			//letztes Komma durch Leerzeichen ersetzen
			if (attribs.GetLength()) {
				attribs.SetAt(attribs.GetLength() - 1,' ');

				CString strSQL;
				strSQL = _T("SELECT ") + attribs + _T(" FROM [") + m_kat + "]";

				// Open the recordset
				rs.Open(CRecordset::forwardOnly, strSQL,
					CRecordset::readOnly | CRecordset::useMultiRowFetch);
				int nFields = rs.GetODBCFieldCount();
				AddColumns(&rs);
//				rs.MoveFirst();
				CString data;
				while(!rs.IsEOF()) {
					data = "page" + SEP;
					data += FillData(&rs,nFields);
					fimp->WriteString(data + "\n");
					rs.MoveNext();
				}
				rs.Close();
			}
		}

		if (m_art.GetLength() > 0) {
			CDynamicBulkset rs(&m_Database);
			CString attribs;
			for(int i=0; i<= MAX_ARTIKEL_ATTRIB;++i) {
				if (mydoc->m_shop.artikel[i].name.GetLength() > 0) {
					if (!IsColumnName(mydoc->m_shop.artikel[i].name,m_art)) 
						attribs += mydoc->m_shop.artikel[i].name + ",";
					else
						attribs += "[" + m_art + "].[" + mydoc->m_shop.artikel[i].name + "],";
				} else {attribs += "\'!_!\',";}
			}
			// Benutzerdefinierte Spalten
			POSITION p = CItem::extra_attrib_name.GetHeadPosition();
			while (p) {
				CCatAttribName *an = CItem::extra_attrib_name.GetAt(p);
				if (an->datatype < CCatAttribName::BDD_MAX) {
					if (an->extname.GetLength() > 0) {
						if (!IsColumnName(an->extname,m_art)) 
							attribs += an->extname + ",";
						else
							attribs += "[" + m_art + "].[" + an->extname + "],";
					} else {attribs += "\'!_!\',";}
				}
				CItem::extra_attrib_name.GetNext(p);
			}

			//letztes Komma durch Leerzeichen ersetzen
			if (attribs.GetLength()) {
				attribs.SetAt(attribs.GetLength() - 1,' ');

				CString strSQL;
				strSQL = _T("SELECT ") + attribs + _T(" FROM [") + m_art + "]";

				// Open the recordset
				rs.Open(CRecordset::forwardOnly, strSQL,
					CRecordset::readOnly | CRecordset::useMultiRowFetch);

				AddColumns(&rs);
//				rs.MoveFirst(); // forwardOnly
				CString data;
				int nFields = rs.GetODBCFieldCount();
				while(!rs.IsEOF()) {
					data = ItemFillData(&rs,nFields);
					fimp->WriteString(data + "\n"); 
					rs.MoveNext();
				}
				rs.Close();
			}
		}

		if ((m_art.GetLength() > 0) && (m_variantenimport)) {
			CDynamicBulkset rs(&m_Database);
			CString m_art = CUtil::GetTablePrefix(mydoc) + "SITM" ;
			CString attribs;
			for(int i=0; i<= MAX_ARTIKEL_ATTRIB;++i) {
				if ((mydoc->m_shop.artikel[i].name.GetLength() > 0) && IsColumnName(mydoc->m_shop.artikel[i].name,m_art)) {
					attribs += "[" + m_art + "].[" + mydoc->m_shop.artikel[i].name + "],";
				} else {
					if (i == HAUPTARTIKEL) {
						attribs += " MITEMID,";
					} else {
						attribs += "\'!_!\',";	
					}
				}
			}
			// Benutzerdefinierte Spalten
			POSITION p = CItem::extra_attrib_name.GetHeadPosition();
			while (p) {
				CCatAttribName *an = CItem::extra_attrib_name.GetAt(p);
				if (an->datatype < CCatAttribName::BDD_MAX) {
					if ((an->extname.GetLength() > 0) && IsColumnName(an->extname,m_art)){
						attribs += "[" + m_art + "].[" + an->extname + "],";
					} else {attribs += "\'!_!\',";}
				}
				CItem::extra_attrib_name.GetNext(p);
			}

			//letztes Komma durch Leerzeichen ersetzen
			if (attribs.GetLength()) {
				attribs.SetAt(attribs.GetLength() - 1,' ');

				CString strSQL;
				strSQL = _T("SELECT ") + attribs + _T(" FROM [") + m_art + "]";

				// Open the recordset
				rs.Open(CRecordset::forwardOnly, strSQL,
					CRecordset::readOnly | CRecordset::useMultiRowFetch);

				AddColumns(&rs);
//				rs.MoveFirst(); // forwardOnly
				CString data;
				int nFields = rs.GetODBCFieldCount();
				while(!rs.IsEOF()) {
					data = ItemFillData(&rs,nFields);
					fimp->WriteString(data + "\n"); 
					rs.MoveNext();
				}
				rs.Close();
			}
		}

		if (m_lis.GetLength() > 0) {
			CDynamicBulkset rs(&m_Database);
			CString attribs;
			for(int i=0; i<= MAX_LISTEN_ATTRIB;++i) {
				if (mydoc->m_shop.listen[i].name.GetLength() > 0) {
					if (!IsColumnName(mydoc->m_shop.listen[i].name,m_lis)) 
						attribs += mydoc->m_shop.listen[i].name + ",";
					else
						attribs += "[" + m_lis + "].[" + mydoc->m_shop.listen[i].name + "],";
				} else {attribs += "\'!_!\',";}
			}
			//letztes Komma durch Leerzeichen ersetzen
			if (attribs.GetLength()) {
				attribs.SetAt(attribs.GetLength() - 1,' ');

				CString strSQL;
				strSQL = _T("SELECT ") + attribs + _T(" FROM [") + m_lis + "]";

				// Open the recordset
				rs.Open(CRecordset::forwardOnly, strSQL,
					CRecordset::readOnly | CRecordset::useMultiRowFetch);

				int nFields = rs.GetODBCFieldCount();
				AddColumns(&rs);
//				rs.MoveFirst();
				CString data;
				while(!rs.IsEOF()) {
					data = "list" + SEP;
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
		fimp->SetLength(0);
	}
	END_CATCH	

	fimp->Close();
	delete fimp;
}


void od_tabselect::AddColumns(CDynamicBulkset* rs)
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
CString od_tabselect::FillData(CDynamicBulkset* rs,int nFields)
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

// für Artikel
CString od_tabselect::ItemFillData(CDynamicBulkset* rs, int nFields)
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
		if (strData != SEP) { //falls Feld nicht leer
			// SEP anhängen
			if (nField !=  (nFields - 1))  // Jedoch nicht beim letzten
				result += SEP;
		}
		// dritt letztes Feld Hauptartikel
		// entscheidet ob Subartikel
		// es muss ungleich SEP und darf nich leer sein
		if (nField ==  HAUPTARTIKEL) {
			bool is_item = FALSE;
			if (m_izu & COD_NULL2EMPTYSTR) { // NULL als Leerstring werten
				if (strData.GetLength() && (strData != SEP) && (strData != "NULL"))
					 is_item = FALSE;  //Variante
				else 
					 is_item = TRUE;   //Artikel
			} else {
				if (strData.GetLength() && (strData != SEP))
					 is_item = FALSE; //Variante
				else 
					 is_item = TRUE;  //Artikel
			}
			if (is_item) 
 			    result = (CString)"item" + SEP + result;
			else 
				result = (CString)"sitm" + SEP + result;
		}
	}
	result = rs->convert(result,m_izu);
	return result;
}

int od_tabselect::DoModal() 
{
	if (CUtil::OpenImportDatabase(m_Database,m_db_name)) {
		return CDialog::DoModal();
	} else {
		return IDABORT; 
	}
}

void od_tabselect::OnOk() 
{
	UpdateData();
	OnOK();
}

void od_tabselect::OnStart() 
{
	UpdateData();

	CString file = mydoc->m_shop.m_Catalog + "\\_import-temp.dbs";
	//ReadDatabase(file);

	int select_deletable_parts;
	CDoImport di(mydoc);

	di.m_nverknpfloeschen=m_nverknpfloeschen;
	di.m_verknpfauto=m_verknpfauto;
	di.m_orderbyimport=m_orderbyimport;
	di.m_addroot = m_addroot;

	CDoImport::IMPORT_TYPE update = CDoImport::IMPORT_DEL ;
	if (m_radio) { // die Tabellen werden nicht gelöscht
		update = CDoImport::IMPORT_UPDATE;
	}

	if (!(select_deletable_parts=di.TestFile(file,SEP,update))) {
		OnCancel();
		return;
	}
	switch(m_radio) {
		case 2: //abgleichen
			if (0 == di.Import(file,SEP,CDoImport::IMPORT_ADJUST,m_loeschen,select_deletable_parts)) {
				OnCancel();
				return;
			}
			break;
		case 1: //aktualisieren
			if (0 == di.Import(file,SEP,CDoImport::IMPORT_UPDATE,m_loeschen)) {
				OnCancel();
				return;
			}
			break;

		case 0: //neu anlegen
			CString notification;

			if (select_deletable_parts & IMP_ITEMS) notification += "ARTIKEL ";
			if (select_deletable_parts & IMP_PAGES) notification += "SEITEN ";
			if (select_deletable_parts & IMP_LISTS) notification += "LISTEN ";
			if (select_deletable_parts & IMP_SITEMS) notification += "VARIANTEN ";

			if (!mydoc->auto_import) {
				if (IDNO == AfxMessageBox("Diese Funktion löscht Daten ("\
+ notification + ") und importiert sie erneut.\n" +
(CString)"Für die Aktualisierung der Daten sollten Sie die Funktion \"Aktualisieren\" wählen.\n" +
(CString)"Sind Sie sicher, dass Sie fortfahren wollen ?",MB_YESNO|MB_ICONQUESTION)) return;
			} else {
				mydoc->m_shop.myMsgBox("deleting data ("+notification+")");
			}
			
			di.DeleteCatalog(select_deletable_parts);
			if (0 == di.Import(file,SEP)) {
				OnCancel();
				return;
			}
			break;
	}	
	UpdateData();
	EndDialog(IDIMPORT_DONE);
}

void od_tabselect::OnBnClickedRadio()
{
	UpdateData();
	if (m_radio == 0) { // Neuimport
		GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
		GetDlgItem(IDC_NVERKNPFLOESCHEN)->EnableWindow(FALSE);
		GetDlgItem(IDC_ORDERBYIMPORT)->EnableWindow(FALSE);
		GetDlgItem(IDC_ADDROOT)->EnableWindow(TRUE);
	}
	if (m_radio == 1) { // hinzufügen und Aktual.
		GetDlgItem(IDC_LOESCHEN)->EnableWindow(TRUE);
		GetDlgItem(IDC_ORDERBYIMPORT)->EnableWindow(TRUE);
		GetDlgItem(IDC_NVERKNPFLOESCHEN)->EnableWindow(TRUE);
		GetDlgItem(IDC_ADDROOT)->EnableWindow(FALSE);
	}
	if (m_radio == 2) { //hinzufügen, Löschen und Aktual.
		GetDlgItem(IDC_NVERKNPFLOESCHEN)->EnableWindow(TRUE);
		GetDlgItem(IDC_ORDERBYIMPORT)->EnableWindow(TRUE);
		GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
		GetDlgItem(IDC_ADDROOT)->EnableWindow(FALSE);
	}
}

void od_tabselect::OnBnClickedConvert()
{
	COD_convert dlg(m_izu);
	if (IDOK==dlg.DoModal()) {
		m_izu = dlg.mode;
	}
}
