// DatenbankErstellen1.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "catobj.h"
#include "catattrib.h"
#include "FileDialogs.h"
#include "util.h"
#include "DatenbankErstellen1.h"
#include "od_catsets.h"
#include "od_Bulkset.h"
#include "Datenbank_Config_dlg.h"
#include <direct.h>
#include "pilotini.h"
#include ".\datenbankerstellen1.h"
#include "dbdefines.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDatenbankErstellen 


CDatenbankErstellen::CDatenbankErstellen(CIstoolDoc *doc, CString* name, int dbtype, CWnd* pParent /*=NULL*/)
	: CDialog(CDatenbankErstellen::IDD, pParent)
	, m_sqlscriptanzg(_T(""))
{
	//{{AFX_DATA_INIT(CDatenbankErstellen)
	// m_info = _T("");
	//}}AFX_DATA_INIT
	pdoc = doc;
	pdb_name = name;
	m_db_vend = dbtype;
	m_strDefaultCharset = Cpilotini::GetProjectProfileString("database","default-charset");
	m_pDBDefines = new CDBDefines();
}

CDatenbankErstellen::~CDatenbankErstellen() {
}

void CDatenbankErstellen::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	//DDX_Text(pDX, IDC_INFO, m_info);
	DDX_Control(pDX, IDC_INFO, m_ctrlInfo);
	DDX_Text(pDX, IDC_SQLSCRIPTANZG, m_sqlscriptanzg);
}


BEGIN_MESSAGE_MAP(CDatenbankErstellen, CDialog)
	//{{AFX_MSG_MAP(CDatenbankErstellen)
	ON_BN_CLICKED(IDC_SCRIPT, OnScript)
	ON_BN_CLICKED(IDC_WECHSELN, OnWechseln)
	ON_BN_CLICKED(IDC_CLEAR, OnClear)
	ON_WM_TIMER()
	ON_COMMAND(IDC_DB_COPY, OnCopy)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_SQLSCRIPT, OnBnClickedSQLScript)
	ON_BN_CLICKED(IDC_DELSCRIPT, OnBnClickedDelscript)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CDatenbankErstellen 

int CDatenbankErstellen::DoModal() 
{
	m_bDBCreated = FALSE;
	int res = CDialog::DoModal();
	return res && m_bDBCreated;
}


BOOL CDatenbankErstellen::OpenDB() {
	if (!CUtil::IsDriverConnect(*pdb_name) && !CUtil::IsGatewayConnect(*pdb_name) ) {
		// close the database
		if (m_Database.IsOpen())
			m_Database.Close();

		// open the database per DSN
		if (pdb_name->GetLength()) {
			//nur DSN holen
			CString DSName = CUtil::GetDSN(*pdb_name);
			if (m_Database.Open(DSName,FALSE,FALSE,"ODBC;")) {
				*pdb_name = m_Database.GetConnectEx();
				return TRUE;
			}
		}

		// no valid DSN --> ODBC Dialog
		if (m_Database.Open(NULL,FALSE,FALSE)) {
			*pdb_name = m_Database.GetConnectEx();
			pdoc->SetModifiedFlag(TRUE);
			SetWindowText("DB anlegen [" + *pdb_name + "]");
			return TRUE;
		}
	}
	if (CUtil::IsDriverConnect(*pdb_name)) {
		//über Driver Connect gehen
		//z.B. Connect = "DRIVER={Microsoft Access Driver (*.mdb)};DBQ=C:\\test.mdb;FIL=MS Access;MaxBufferSize=2048;PageTimeout=5;";
		// wg. relativen Pfaden ins Projektverz. wechseln
		CString dir;
		CString data = pdoc->m_shop.m_Catalog;

		// close the database
		if (m_Database.IsOpen())
			m_Database.Close();
	
		_getcwd(dir.GetBuffer(1024), 1024);
		_chdir(data);

		if (m_Database.Open(NULL,FALSE,FALSE,*pdb_name)) {
				_chdir(dir);
				return TRUE;
		}
		_chdir(dir);

	} else {
		

	}
	return FALSE;
}


void CDatenbankErstellen::OnWechseln() 
{
	CDatenbank_Config_dlg dlg;
	dlg.m_ODBC =  0;
	int type;
	if (pdb_name->GetLength()) {
		dlg.m_dsnstrinklpass = *pdb_name;
		dlg.m_dsnstr = CUtil::ReplaceDBPWD(*pdb_name);
		type =  CUtil::IsGatewayConnect(*pdb_name);
		if ( type == 2) { // mysql
			dlg.m_ODBC =  2;
			dlg.m_dbname = CUtil::GetConnectDB(*pdb_name,0);
			dlg.m_dbpassword = CUtil::GetConnectPwd(*pdb_name,0);
			dlg.m_dbuser = CUtil::GetConnectUserId(*pdb_name,0);
		}
		if (type == 1) { //Access
			dlg.m_ODBC =  1;
			dlg.m_mdbfile = CUtil::GetConnectMdbFile(*pdb_name,0);
			dlg.m_driver = CUtil::GetConnectDriver(*pdb_name,0);
		}
	}
	dlg.m_db_vend = m_db_vend;
	if (IDOK == dlg.DoModal()) {
		if (dlg.m_ODBC == 0) {
			CString temp  = dlg.m_dsnstrinklpass;
			if (temp != *pdb_name) {
 	   			if (AfxMessageBox("Der Connectstring hat sich geändert.\n" + temp + "\nWollen Sie diese Änderung übernehmen ?",
						MB_YESNO|MB_ICONEXCLAMATION) != IDYES) return;
					*pdb_name = temp;
					pdoc->SetModifiedFlag(TRUE);
					SetWindowText("DB anlegen [" + *pdb_name + "]");
			}
		}
		if (dlg.m_ODBC == 1) {
			CString temp = CUtil::BuildGatewayAccessDSN(dlg.m_driver,dlg.m_mdbfile);
			if (temp != *pdb_name) {
 	   			if (AfxMessageBox("Der Connectstring hat sich geändert.\n" + temp + "\nWollen Sie diese Änderung übernehmen ?",
						MB_YESNO|MB_ICONEXCLAMATION) != IDYES) return;
					*pdb_name = temp;
					pdoc->SetModifiedFlag(TRUE);
					SetWindowText("DB anlegen [" + *pdb_name + "]");
			}
		}
		if (dlg.m_ODBC == 2) {
			CString temp = CUtil::BuildGatewayMysqlDSN(dlg.m_dbname,dlg.m_dbuser,dlg.m_dbpassword);
			if (temp != *pdb_name) {
 	   			if (AfxMessageBox("Der Connectstring hat sich geändert.\n" + temp + "\nWollen Sie diese Änderung übernehmen ?",
						MB_YESNO|MB_ICONEXCLAMATION) != IDYES) return;
					*pdb_name = temp;
					pdoc->SetModifiedFlag(TRUE);
					SetWindowText("DB anlegen [" + *pdb_name + "]");
			}
		}
		UpdateData();
	}
	if (pdb_name->IsEmpty()) {	/* Noch keine DB eingetragen */
		GetDlgItem(IDC_SCRIPT)->EnableWindow(FALSE);
		GetDlgItem(IDC_CLEAR)->EnableWindow(FALSE);
	} else {
		GetDlgItem(IDC_SCRIPT)->EnableWindow(TRUE);
		GetDlgItem(IDC_CLEAR)->EnableWindow(TRUE);
	}
}


int CDatenbankErstellen::executeSQL(CString stmt)
{
	CString errstr;
	CString result;
	int err = 0;

	if (!CUtil::IsGatewayConnect(*pdb_name)) {

		try
		{
		m_Database.ExecuteSQL(stmt);
		}
		catch(CDBException *e)
		{
			result = e->m_strError + "\r\n" + e->m_strStateNativeOrigin + "\r\n";
			err = e->m_nRetCode; errstr.Format("%d",err);
		}
	} else { // SQL per Gateway posten
		err = CUtil::PostSQL(*pdb_name,&stmt,&errstr);
	}
	if (!err) 
	{
		AddInfoLine(stmt);
		AddInfoLine(result + "ok " + errstr + " \r\n");
		++count_ok;
	}
	else { 
		CString data;
		data = stmt + "\r\n--> " + errstr + " : " + result + "\r\n";
		pdoc->m_shop.myLogLine("db-stmterr",data);

		AddInfoLine(stmt, TRUE);
		AddInfoLine(result + "ok " + errstr + " \r\n", TRUE);
		++count_err;
	}
	return err;
}

BOOL CDatenbankErstellen::ExistsTable(CString name)
{
	CTables tableset(&m_Database);

	char lpszType[64];

	strcpy_s(lpszType, "'TABLE','VIEW'");
	if (!tableset.Open(NULL,NULL,NULL,lpszType,CRecordset::forwardOnly))
		return FALSE;

//	m_pTableset->MoveFirst();
	while (!tableset.IsEOF())
	{
		if (tableset.m_strTableName.MakeLower() == name.MakeLower())
		{
			tableset.Close();
			return TRUE; // Ja gefunden
		}
		tableset.MoveNext();
	}
	tableset.Close();
	return FALSE;
}

void CDatenbankErstellen::OnScript() 
{
	BOOL is_ol2 = FALSE;
	is_ol2 = CUtil::LicenseGetOL2(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey);

	count_ok = 0;
	count_err = 0;
	count_test = 0;
	CString tname;
	CString benutzerfelder;
	//POSITION p;

	CString prefix = CUtil::GetTablePrefix(pdoc);	

	AddInfoLine("---------------- start -----------------------\r\n");
	//m_info += ("---------------- start -----------------------\r\n\r\n");

	if ( (! ((CIstoolApp*) AfxGetApp())->AutoFlag) ) 
		if (AfxMessageBox("Sind sie sicher, dass Sie alle Stammdatentabellen\nlöschen wollen ? Durch das Neuanlegen\nwerden alle Stammdaten gelöscht.",
			MB_YESNO|MB_ICONEXCLAMATION) != IDYES) return;

	if (!CUtil::IsGatewayConnect(*pdb_name)) {
		if (!OpenDB())
			return;
	} else { // bei Gateway-Connect muss zuerst dafür gesorgt werden, dass die Scripte
		     // installiert sind.

		pdoc->OnCommonWebsite(pdoc->m_shop.m_destin == 0,TRUE); // FALSE = für Internet
	}
//////////////////////////////////////////////////

	tname = "ITEM";
	if (pISTOOLDOC->m_shop.dra_items) {// Replikation der Artikel abgeschaltet
		if (!ExistsTable(prefix + tname)) { 
			CreateITEM(prefix,tname, false);
		}
	} else {
		CreateITEM(prefix,tname, false);
	}
	

	if (is_ol2) {
		tname = "ITEMOL";
		if (!ExistsTable(prefix + tname)) {
			CreateITEM(prefix,tname,true);
		}
	}

	tname = "PAGE";
	if (pISTOOLDOC->m_shop.dra_pages) {// Replikation der Artikel abgeschaltet
		if (!ExistsTable(prefix + tname)) { 
			CreatePAGE(prefix,tname,false);
		}
	} else {
		CreatePAGE(prefix,tname,false);
	}
	

	if (is_ol2) {
		tname = "PAGEOL";
		if (!ExistsTable(prefix + tname)) {
			CreatePAGE(prefix,tname,true);
		}
	}
////////////////////////////////

	
	tname = "KIP";
	if (pISTOOLDOC->m_shop.dra_kip) {// Replikation des kundeindividuellen Preises abgeschaltet
		if (!ExistsTable(prefix + tname)) {
			CreateKIP(prefix,tname);
		}
	} else {
		CreateKIP(prefix,tname);
	}

////////////////////////////////

	tname = "LIST";
	if (pISTOOLDOC->m_shop.dra_lists) {// Replikation der Artikel abgeschaltet
		if (!ExistsTable(prefix + tname)) { 
			CreateLIST(prefix,tname, false);
		}
	} else {
		CreateLIST(prefix,tname, false);
	}

	if (is_ol2) {
		tname = "LISTOL";
		if (!ExistsTable(prefix + tname)) {
			CreateLIST(prefix,tname, true);
		}
	}

////////////////////////////////////////////////////////////
	tname = "SITM";
	if (pISTOOLDOC->m_shop.dra_items) {// Replikation der Artikel abgeschaltet
		if (!ExistsTable(prefix + tname)) { 
			CreateSITM(prefix, tname, false);
		}
	} else {
		CreateSITM(prefix, tname, false);
	}
		

	if (is_ol2) {
		tname = "SITMOL";
		if (!ExistsTable(prefix + tname)) {
			CreateSITM(prefix,tname,true);
		}
	}

	/*
	benutzerfelder = "";
	p = CHaendlerData::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			benutzerfelder += ", " + an->name + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
		}
		CHaendlerData::extra_attrib_name.GetNext(p);
	}

	if (m_db_vend == CShop::SQLSRV) {
		executeSQL("DROP INDEX "+ prefix + "MERCH.MERCHIDX");
	} else {
		executeSQL("DROP INDEX MERCHIDX ON "+ prefix + "MERCH");
	}
	executeSQL("DROP TABLE "+ prefix + "MERCH");

	if (m_db_vend == CShop::MySQL)
	{
		executeSQL("CREATE TABLE "+ prefix + "MERCH (EMAIL VARCHAR(80), EMAILREPLY VARCHAR(80), MERCH_ACK VARCHAR(100),\
				EMAIL2 VARCHAR(80), MERCH_ACK2 VARCHAR(100), FORMEMAIL VARCHAR(80),\
				ID CHAR(40) NOT NULL, CUST_ACK VARCHAR(100), LOGO VARCHAR(100), NAME VARCHAR(100), URL VARCHAR(100), ZUSTATZ VARCHAR(255),\
				CSUBJ VARCHAR(255), MSUBJ VARCHAR(255), STANDARD CHAR(2), SUBC CHAR(40),\
				RIANZ INT, RSATZ CHAR(10), RTEXT CHAR(80), RAB CHAR(10),\
				VKIANZ INT, VKBET CHAR(20),VKTEXT CHAR(60),VKBIS CHAR(20),\
				MKIANZ INT, MKBET CHAR(20), MKTEXT CHAR(60), MKBIS CHAR(20), DEFUSER CHAR(20),\
				ZKIANZ INT, BDVORL VARCHAR(255), USTINAZ INT, NETTO INT,IMPDATEI CHAR(80),IMPRESSUM LONGTEXT " + benutzerfelder +") " + m_strDefaultCharset);
	}
	else
	{
		executeSQL("CREATE TABLE "+ prefix + "MERCH (EMAIL VARCHAR(80), EMAILREPLY VARCHAR(80), MERCH_ACK VARCHAR(100),\
				EMAIL2 VARCHAR(80), MERCH_ACK2 VARCHAR(100), FORMEMAIL VARCHAR(80),\
				ID CHAR(40) NOT NULL, CUST_ACK VARCHAR(100), LOGO VARCHAR(100), NAME VARCHAR(100), URL VARCHAR(100), ZUSTATZ VARCHAR(255),\
				CSUBJ VARCHAR(255), MSUBJ VARCHAR(255), STANDARD CHAR(2), SUBC CHAR(40),\
				RIANZ INT, RSATZ CHAR(10), RTEXT CHAR(80), RAB CHAR(10),\
				VKIANZ INT, VKBET CHAR(20),VKTEXT CHAR(60),VKBIS CHAR(20),\
				MKIANZ INT, MKBET CHAR(20), MKTEXT CHAR(60), MKBIS CHAR(20), DEFUSER CHAR(20),\
				ZKIANZ INT, BDVORL VARCHAR(255), USTINAZ INT, NETTO INT,IMPDATEI CHAR(80),IMPRESSUM LONGTEXT " + benutzerfelder +")");
	}
	
	
	executeSQL("CREATE UNIQUE INDEX MERCHIDX ON "+ prefix + "MERCH (ID)");
	*/

	CreateTABLEWrapper(prefix, "MERCH", is_ol2);

//////////////////////////////////////////////////	
	tname = "ADR";

	if (pISTOOLDOC->m_shop.dra_address) {// Replikation der Adressdaten abgeschaltet
		if (!ExistsTable(prefix + tname)) { 
			CreateADR(prefix,tname,FALSE);
		}
	} else {
			CreateADR(prefix,tname,FALSE);
	}

//////////////////////////////////////////////////	
	tname = "USR";

	if (pISTOOLDOC->m_shop.dra_user) {// Replikation der Kundendaten abgeschaltet
		if (!ExistsTable(prefix + tname)) { 
			CreateUSR(prefix,tname,FALSE);
		}
	} else {
			CreateUSR(prefix,tname,FALSE);
	}


//////////////////////////////////////////////////
	tname = "ISCAT";
	if (pISTOOLDOC->m_shop.dra_items) {// Replikation der Artikel abgeschaltet
		if (!ExistsTable(prefix + tname)) { 
			CreateISCAT(prefix, tname);
		}
	} else {
		CreateISCAT(prefix, tname);
	}
	

	if (is_ol2) {
		tname = "ISCATOL";
		if (!ExistsTable(prefix + tname)) {
			CreateISCAT(prefix,tname);
		}
	}

	tname = "PSCAT";
	
	if (pISTOOLDOC->m_shop.dra_pages) {// Replikation der Seiten abgeschaltet
		if (!ExistsTable(prefix + tname)) { 
			CreatePSCAT(prefix, tname, false);
		}
	} else {
		CreatePSCAT(prefix, tname, false);
	}
	
	if (is_ol2) {
		tname = "PSCATOL";
		if (!ExistsTable(prefix + tname)) {
			CreatePSCAT(prefix,tname, true);
		}
	}

	
	if (!ExistsTable(prefix + "OLIST"))
		CreateOLIST(prefix);
	else {
		// Favoriten werden jetzt generell nicht mehr gelöscht, sondern nur neu erstellt wenn nicht vorhanden!
		/*if (!pdoc->m_shop.m_bwegdaten_naendern) {
			if (pdoc->m_shop.myMsgBox("Sind sie sicher, dass Sie auch\ndie Bestelllisten (Favoriten) löschen wollen?\n",
				MB_YESNO|MB_ICONEXCLAMATION) == IDYES) {
				CreateOLIST(prefix);
			}
		}*/
	}

	if (!ExistsTable(prefix + "ORDERS"))
		CreateORDERS(prefix);
	else {

		if (!is_ol2) { // auf keinen Fall Bestellungen löschen
			if (!pISTOOLDOC->m_shop.dra_orders) {// Replikation der Bstellungen abgeschaltet
				if (!pdoc->m_shop.m_bwegdaten_naendern ) {
					if (pdoc->m_shop.myMsgBox("Sind sie sicher, dass Sie auch\ndie Bestelldaten löschen wollen?\n",
						MB_YESNO|MB_ICONEXCLAMATION) == IDYES) {
						CreateORDERS(prefix);
					}
				}
			}
		}
	}
/////////////////////////////////////////////////////////
	tname = "SITSCAT";
	if (pISTOOLDOC->m_shop.dra_items) {// Replikation der Artikel abgeschaltet
		if (!ExistsTable(prefix + tname)) { 
			CreateSITSCAT(prefix, tname, false);
		}
	} else {
		CreateSITSCAT(prefix, tname, false);
	}
	
	if (is_ol2) {
		tname = "SITSCATOL";
		if (!ExistsTable(prefix + tname)) {
			CreateSITSCAT(prefix,tname, true);
		}
	}

	if (!ExistsTable(prefix + "USRDYN"))
		CreateUSRDYN(prefix);


	if (!ExistsTable(prefix + "NOTIFY"))
		CreateNOTIFY(prefix);


/* Diese Tabelle ist nich veränderbar
  else {
		if (!pdoc->m_shop.m_bwegdaten_naendern ) {
			if (pdoc->m_shop.myMsgBox("Sind sie sicher, dass Sie auch\ndie dynamischen Kundendaten löschen wollen?\n",
				MB_YESNO|MB_ICONEXCLAMATION) == IDYES) {
				CreateUSRDYN(prefix);
			}
		}
	}
*/	

   // nur anlegen, falls noch nicht da
   tname = "STATICURLS";
   if (!ExistsTable(prefix + tname)) 
		CreateSTATICURLS(prefix, tname);

	/*
	executeSQL("DROP TABLE "+ prefix + "PAYADD");
	if (m_db_vend == 1)
	{
		executeSQL("CREATE TABLE "+ prefix + "PAYADD (PAYID INT NOT NULL,\
		SID INT NOT NULL,\
		ZSCODE INT NOT NULL,\
		NAME VARCHAR(255),\
		FORM VARCHAR(255),\
		CUSTACK VARCHAR(255),\
		PRICE CHAR(25),\
		PRICELIMIT CHAR(25),\
		PRICEAD CHAR(25),\
		LANG INT) " + m_strDefaultCharset);	// Feld für Sprache
	}
	else
	{
		executeSQL("CREATE TABLE "+ prefix + "PAYADD (PAYID INT NOT NULL,\
		SID INT NOT NULL,\
		ZSCODE INT NOT NULL,\
		NAME VARCHAR(255),\
		FORM VARCHAR(255),\
		CUSTACK VARCHAR(255),\
		PRICE CHAR(25),\
		PRICELIMIT CHAR(25),\
		PRICEAD CHAR(25),\
		LANG INT)");	// Feld für Sprache
	}*/
	CreateTABLEWrapper(prefix, "PAYADD", is_ol2);
	

	// Für Synonymsuche!

	/*executeSQL("DROP TABLE " + prefix + "SYNONYME");
	if(m_db_vend == 1)
	{
		executeSQL("CREATE TABLE " + prefix + "SYNONYME(KEYWORD CHAR(80) NOT NULL,\
						SYNONYM VARCHAR(255),\
						PRIMARY KEY(KEYWORD)\
						) " + m_strDefaultCharset);
	}
	else
	{
		executeSQL("CREATE TABLE " + prefix + "SYNONYME(KEYWORD CHAR(80) NOT NULL,\
						SYNONYM VARCHAR(255),\
						PRIMARY KEY(KEYWORD)\
						);");
	}*/
	CreateTABLEWrapper(prefix, "SYNONYME", is_ol2);
	
	// Globale Konstanten

	/*executeSQL("DROP TABLE " + prefix + "GLOBALS");
	if(m_db_vend == 1)
	{
		executeSQL("CREATE TABLE " + prefix + "GLOBALS(KEYWORD CHAR(80) NOT NULL,\
                        CLASS CHAR(80) NOT NULL,\
						TXTVAL LONGTEXT,\
						INTVAL INTEGER,\
						PRIMARY KEY(KEYWORD,CLASS)\
						) " + m_strDefaultCharset);
	}
	else
	{
		executeSQL("CREATE TABLE " + prefix + "GLOBALS(KEYWORD CHAR(80) NOT NULL,\
                        CLASS CHAR(80) NOT NULL,\
						TXTVAL LONGTEXT,\
						INTVAL INTEGER,\
						PRIMARY KEY(KEYWORD,CLASS))");
	}*/
	// Werte renschreiben
	CreateTABLEWrapper(prefix, "GLOBALS", is_ol2);
	FillGlobals(prefix);
		
	//executeSQL("CREATE UNIQUE INDEX PAYADDPK ON "+ prefix + "PAYADD (PAYID)");

	
	/*executeSQL("DROP TABLE "+ prefix + "MERPAY");
	if (m_db_vend == 1)
	{
		executeSQL("CREATE TABLE "+ prefix + "MERPAY (MID CHAR(25) NOT NULL,PID INT NOT NULL) " + m_strDefaultCharset);
	}
	else
	{
		executeSQL("CREATE TABLE "+ prefix + "MERPAY (MID CHAR(25) NOT NULL,PID INT NOT NULL)");
	}
	
	executeSQL("CREATE UNIQUE INDEX MERPAYPK ON "+ prefix + "MERPAY (MID,PID)");
	*/
	CreateTABLEWrapper(prefix, "MERPAY", is_ol2);
	
	/*
	executeSQL("DROP TABLE "+ prefix + "UDFORM");
	if (m_db_vend == 1)
	{
		executeSQL("CREATE TABLE "+ prefix + "UDFORM (FORMID INT NOT NULL,PGID INT NOT NULL,\
	TYPE INT, UDC VARCHAR(200), MAIL_SUBJ VARCHAR(200), MERCH_MTEMPL VARCHAR(200),CUST_MTEMPL VARCHAR(200),NEXTPGID INT,\
	ATYPE INT, ATEMPL VARCHAR(200), CAPTCHA INT NOT NULL) " + m_strDefaultCharset);
	}
	else
	{
		executeSQL("CREATE TABLE "+ prefix + "UDFORM (FORMID INT NOT NULL,PGID INT NOT NULL,\
	TYPE INT, UDC VARCHAR(200), MAIL_SUBJ VARCHAR(200), MERCH_MTEMPL VARCHAR(200),CUST_MTEMPL VARCHAR(200),NEXTPGID INT,\
	ATYPE INT, ATEMPL VARCHAR(200), CAPTCHA INT NOT NULL)");
	}
	

	executeSQL("CREATE UNIQUE INDEX UFORMIDPK ON "+ prefix + "UDFORM (FORMID)");
	*/
	CreateTABLEWrapper(prefix, "UDFORM", is_ol2);
	
	/*
	executeSQL("DROP TABLE "+ prefix + "ADFORM");
	if (m_db_vend == 1)
	{
		executeSQL("CREATE TABLE "+ prefix + "ADFORM (FORMID INT NOT NULL,PGID INT NOT NULL,\
	TYPE INT, TARGETOPERATION CHAR(32), TARGETTABLE CHAR(32), TAREGTWHERE VARCHAR(100), MAIL_SUBJ VARCHAR(100), MERCH_MTEMPL VARCHAR(100),CUST_MTEMPL VARCHAR(100),NEXTPGID INT) " + m_strDefaultCharset);
	}
	else
	{
		executeSQL("CREATE TABLE "+ prefix + "ADFORM (FORMID INT NOT NULL,PGID INT NOT NULL,\
	TYPE INT, TARGETOPERATION CHAR(32), TARGETTABLE CHAR(32), TAREGTWHERE VARCHAR(100), MAIL_SUBJ VARCHAR(100), MERCH_MTEMPL VARCHAR(100),CUST_MTEMPL VARCHAR(100),NEXTPGID INT)");
	}
	executeSQL("CREATE UNIQUE INDEX AFORMIDPK ON "+ prefix + "ADFORM (FORMID)");
	*/
	CreateTABLEWrapper(prefix, "ADFORM", is_ol2);

	tname = "SHOPLOG";
	if (!ExistsTable(prefix + tname)) { 
		CreateSHOPLOG(prefix,tname);
	}

	CString end;
	end.Format("---------------- fertig --------------------\r\n%5d ok\r\n%5d erfolglos\r\n%5d gesamt\r\n\r\n",
			    count_ok,count_err,count_ok + count_err);
	AddInfoLine(end);
	//m_info += end;
	
	if (m_sqlfile.GetLength()) {
		CString m_VorlagenVerz = pISTOOLDOC->m_shop.m_Catalog;
		CString userdef;
		userdef.Format("---------------- benutzerdef. SQL Script --------------------\r\n" + m_sqlfile + "\r\n");
		AddInfoLine(userdef);
		userdef_sql(m_VorlagenVerz + "\\" + m_sqlfile);	
	}

	CString data;
	data.Format("SQL stmt executed %5d ok%5d error %5d total",count_ok,count_err,count_ok + count_err);
	UpdateData(FALSE);
	CWnd* pWnd = GetDlgItem(IDC_INFO);
	if (pWnd) {
		((CEdit*)pWnd)->LineScroll(((CEdit*)pWnd)->GetLineCount());
	}
	pdoc->m_shop.myLogLine("db-create",data);
	m_bDBCreated = TRUE;

	CUtil::ExecuteCallback("on_after_createdatase");
}


void CDatenbankErstellen::CreateSHOPLOG(CString prefix, CString tname) {
	CreateTABLEWrapper(prefix, tname, false);
	/*
	if(m_db_vend == 1)
	{
		executeSQL("CREATE TABLE "+ prefix + tname + " (ID INT NOT NULL AUTO_INCREMENT PRIMARY KEY ,\
													LTIME INT NOT NULL,\
													TYPE CHAR(1) NOT NULL,\
													CMD CHAR(32),\
													SESSION CHAR(32) NOT NULL,\
													PARAMETER VARCHAR(80),\
													PRODCNT INT DEFAULT NULL,\
													LIST1V INT DEFAULT NULL,\
													LIST2V INT DEFAULT NULL,\
													FOUNDITEMS INT,\
													PROTOCOL CHAR(1) NOT NULL,\
													BROWSER VARCHAR(255),\
													HID INT,\
													KDNR CHAR(32),\
													WKPRODSUM DECIMAL(10,2),\
													ADSOURCE VARCHAR(255),\
													HOST VARCHAR(255) ) " + m_strDefaultCharset);

		executeSQL("CREATE INDEX  SHOPLOGTIME ON "+ prefix + "SHOPLOG (LTIME)");
	} else {
		executeSQL("CREATE TABLE "+ prefix + tname + " (ID COUNTER,\
													LTIME INT NOT NULL,\
													TYPE CHAR(1) NOT NULL,\
													CMD CHAR(32),\
													SESSION CHAR(32) NOT NULL,\
													PARAMETER VARCHAR(80),\
													PRODCNT INT,\
													LIST1V INT,\
													LIST2V INT,\
													PROTOCOL CHAR(1) NOT NULL,\
													KDNR CHAR(32),\
													FOUNDITEMS INT,\
													HID INT,\
													WKPRODSUM CURRENCY,\
													BROWSER VARCHAR(255),\
													ADSOURCE VARCHAR(255),\
													HOST VARCHAR(255) )");
	}*/
}

void CDatenbankErstellen::CreateSTATICURLS(CString prefix, CString tname) {
	CreateTABLEWrapper(prefix, tname, false);
	/*
  if (m_db_vend == CShop::MySQL) { //nur für MySQL
		executeSQL("CREATE TABLE "+ prefix + tname + " (\
		ITEMID VARCHAR(40) NOT NULL,\
		PGID INTEGER NOT NULL,\
		SUBPAGE INTEGER NOT NULL,\
		SUBCATID INTEGER NOT NULL,\
		URL VARCHAR(255) NOT NULL,\
		CMD VARCHAR(250) NOT NULL,\
		PRIMARY KEY (ITEMID,PGID,SUBPAGE,SUBCATID,URL),\
		INDEX IDX_CMD (CMD),\
		INDEX IDX_URL (URL))");
  }*/
}



void CDatenbankErstellen::CreateORDERS(CString prefix) {
	CreateTABLEWrapper(prefix, "ORDERS", false);
	CreateTABLEWrapper(prefix, "OITEMS", false);
/*
	{
		CString	benutzerfelder = "";

		//COrderItem::extra_attrib_name.RemoveHead(); SESSIONID doppelt
		//COrderItem::extra_attrib_name.RemoveTail(); KUNDENNR doppelt

		POSITION p = COrderItem::extra_attrib_name.GetHeadPosition();
		while (p) {
			CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(p);
			if (an->datatype < CCatAttribName::BDD_MAX) { 
				// benutzerdef. Felder
				benutzerfelder += ", " + an->name + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
			} else {
				// Standardfelder
				benutzerfelder += ", " + an->colname + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
			}
			COrderItem::extra_attrib_name.GetNext(p);
		}


//		Benutzerdef Felder des Kunden
		p = CUserData::extra_attrib_name.GetHeadPosition();
		while (p) {
			CCatAttribName *an = CUserData::extra_attrib_name.GetAt(p);
			if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
				benutzerfelder += ", " + an->name + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
			}
			CUserData::extra_attrib_name.GetNext(p);
		}

		CString savecart; 

		savecart = " SAVECART LONGTEXT ";

		executeSQL("DROP TABLE "+ prefix + "ORDERS");
		if (m_db_vend == 1) // MySQL
		{
			executeSQL("CREATE TABLE "+ prefix + "ORDERS ( "
									+ savecart +  benutzerfelder + ") " + m_strDefaultCharset);
		}
		else
		{
			executeSQL("CREATE TABLE "+ prefix + "ORDERS ( "
									 + savecart +  benutzerfelder + ")");
		}
		

		executeSQL("CREATE INDEX ORDKDNRIDX ON "+ prefix + "ORDERS (KUNDENNR)");
		executeSQL("CREATE INDEX ORDSESSIDX ON "+ prefix + "ORDERS (SESSIONID)");
		executeSQL("CREATE INDEX ORDOTIMIDX ON "+ prefix + "ORDERS (OTIME)");
		executeSQL("CREATE INDEX ORDORDNIDX ON "+ prefix + "ORDERS (ORDERNR)");
		executeSQL("CREATE UNIQUE INDEX ORDSETIIDX ON "+ prefix + "ORDERS (SESSIONID,ORDERNR)");
	}
	{

		CString	benutzerfelder = "";

		POSITION p = COrderList::extra_attrib_name.GetHeadPosition();
		while (p) {
			CCatAttribName *an = COrderList::extra_attrib_name.GetAt(p);
			if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
				benutzerfelder += ", " + an->name + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
			}
			COrderList::extra_attrib_name.GetNext(p);
		}

		executeSQL("DROP TABLE "+ prefix + "OITEMS");

		if (m_db_vend == 1)
		{
			executeSQL("CREATE TABLE "+ prefix + "OITEMS (ITEMID CHAR(40) NOT NULL,\
									ITEMLIST1 INT,\
									ITEMLIST2 INT,\
									POSITION INT,\
									ITEMMEMO1 VARCHAR(255),\
									ITEMMEMO2 VARCHAR(255),\
									COUNT INT,\
									PRICE INT,\
									OTIME INT,\
									SESSIONID CHAR(25),\
									STATUS INT,\
									ORDERNR INT"
									+ benutzerfelder + ") " + m_strDefaultCharset);
		}
		else
		{
			executeSQL("CREATE TABLE "+ prefix + "OITEMS (ITEMID CHAR(40) NOT NULL,\
									ITEMLIST1 INT,\
									ITEMLIST2 INT,\
									POSITION INT,\
									ITEMMEMO1 VARCHAR(255),\
									ITEMMEMO2 VARCHAR(255),\
									COUNT INT,\
									PRICE INT,\
									OTIME INT,\
									SESSIONID CHAR(25),\
									STATUS INT,\
									ORDERNR INT"
									+ benutzerfelder + ")");
		}
		

		executeSQL("CREATE INDEX OITITEMIDX ON "+ prefix + "OITEMS (ITEMID)");
		executeSQL("CREATE INDEX OITSESSIDX ON "+ prefix + "OITEMS (SESSIONID)");
		executeSQL("CREATE INDEX OITORDEIDX ON "+ prefix + "OITEMS (ORDERNR)");
		executeSQL("CREATE UNIQUE INDEX OITOTIMIDX ON "+ prefix + "OITEMS (ORDERNR,ITEMID,ITEMLIST1,ITEMLIST2,POSITION)");
	}*/
}

void CDatenbankErstellen::CreateOLIST(CString prefix) {
	CreateTABLEWrapper(prefix, "OLIST", false);
	/*
				executeSQL("DROP TABLE "+ prefix + "OLIST");
				if (m_db_vend == 1)
				{
					executeSQL("CREATE TABLE "+ prefix + "OLIST (ITEMID CHAR(40) NOT NULL,\
											KUNDENNR CHAR(25) NOT NULL,\
											SCID INT NOT NULL,\
											MERCHID CHAR(25) NOT NULL,\
											OTIME INT) " + m_strDefaultCharset);
				}
				else
				{
					executeSQL("CREATE TABLE "+ prefix + "OLIST (ITEMID CHAR(40) NOT NULL,\
											KUNDENNR CHAR(25) NOT NULL,\
											SCID INT NOT NULL,\
											MERCHID CHAR(25) NOT NULL,\
											OTIME INT)");
				}
				
				executeSQL("CREATE INDEX OLITEMIDX ON "+ prefix + "OLIST (ITEMID)");
				executeSQL("CREATE INDEX OLKDNRIDX ON "+ prefix + "OLIST (KUNDENNR)");
				executeSQL("CREATE UNIQUE INDEX OLITKDNRIDX ON "+ prefix + "OLIST (ITEMID,KUNDENNR)");*/
}


void CDatenbankErstellen::CreateUSRDYN(CString prefix) {
	CreateTABLEWrapper(prefix, "USRDYN", false);
	/*
				executeSQL("DROP TABLE "+ prefix + "USRDYN");
				if (m_db_vend == 1)
				{
					executeSQL("CREATE TABLE "+ prefix + "USRDYN (KUNDENNR CHAR(25) NOT NULL,\
											COUNT INT,\
											PRICE INT,\
											RES1 CHAR(25),\
											SESSIONID CHAR(25),\
											CTIME INT) " + m_strDefaultCharset);
				}
				else
				{
					executeSQL("CREATE TABLE "+ prefix + "USRDYN (KUNDENNR CHAR(25) NOT NULL,\
											COUNT INT,\
											PRICE INT,\
											RES1 CHAR(25),\
											SESSIONID CHAR(25),\
											CTIME INT)");
				}
				
				executeSQL("CREATE INDEX UDYKDNRIDX ON "+ prefix + "USRDYN (KUNDENNR)");*/
}


void CDatenbankErstellen::CreateNOTIFY(CString prefix) {
	CreateTABLEWrapper(prefix, "NOTIFY", false);
}



void CDatenbankErstellen::CreateLIST(CString prefix, CString tname, BOOL ol2) {
	CreateTABLEWrapper(prefix, tname, ol2);
	/*
	executeSQL("DROP TABLE "+ prefix + tname);

	CString SQLtxt;
	
	if (ol2) {
		SQLtxt = ", MERCHID CHAR(25) NOT NULL";
	}

	if (m_db_vend != CShop::ACCE97 && m_db_vend != CShop::SQLSRV) {
		if (m_db_vend == CShop::MySQL)
			{
				executeSQL("CREATE TABLE "+ prefix + tname + " (LIID VARCHAR(250), DESCR LONGTEXT " + SQLtxt + ") " + m_strDefaultCharset);
			}
			else
			{
				executeSQL("CREATE TABLE "+ prefix  + tname + " (LIID VARCHAR(250), DESCR LONGTEXT " + SQLtxt + " )");
			}
		
	} else  {
		if (m_db_vend == CShop::SQLSRV)
			executeSQL("CREATE TABLE "+ prefix +  tname + " (LIID VARCHAR(250), DESCR VARCHAR(7800) " + SQLtxt + " )");
		else
			executeSQL("CREATE TABLE "+ prefix +  tname + " (LIID VARCHAR(250), DESCR LONGTEXT " + SQLtxt + " )");

		executeSQL("CREATE UNIQUE INDEX LIIDIDX ON "+ prefix + tname + " (LIID)");
	}
	if (!ol2) {
		executeSQL("CREATE UNIQUE INDEX LIIDIDX ON "+ prefix + tname + " (LIID)");
	} else {
		executeSQL("CREATE UNIQUE INDEX LIIDIDX ON "+ prefix + tname + " (LIID,MERCHID)");
	}	*/
}


void CDatenbankErstellen::CreateADR(CString prefix, CString tname, BOOL ol2) {
	CreateTABLEWrapper(prefix, "ADR", false);
}

void CDatenbankErstellen::CreateUSR(CString prefix, CString tname, BOOL ol2) {
	CreateTABLEWrapper(prefix, tname, ol2);
	/*
	executeSQL("DROP INDEX LOGINIDX ON " + prefix + tname);

	if (ol2) {
		executeSQL("DROP INDEX HAENDLERIDX ON "+ prefix +  tname);
	}

	CString benutzerfelder = "";

	POSITION p = CUserData::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			benutzerfelder += ", " + an->name + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
		}
		CUserData::extra_attrib_name.GetNext(p);
	}
	executeSQL("DROP TABLE "+ prefix + tname);
	if (m_db_vend != CShop::ACCE97) {
		if(m_db_vend == 1)
		{
			executeSQL("CREATE TABLE "+ prefix + tname + " (  HAENDLERID CHAR(40),\
									KUNDENNR VARCHAR(25) PRIMARY KEY,\
									LOGIN VARCHAR(255) NOT NULL,\
									PASSWORD VARCHAR(255),\
									ANMERK VARCHAR(200),\
									ANREDE VARCHAR(80),\
									VORNAME VARCHAR(80),\
									NAME VARCHAR(80),\
									FIRMA VARCHAR(80),\
									ORT VARCHAR(80),\
									PLZ VARCHAR(80),\
									STRASSE VARCHAR(80),\
									EMAIL VARCHAR(80),\
									TEL VARCHAR(80),\
									FAX VARCHAR(80),\
									LKZ VARCHAR(80),\
									RABATT CHAR(10),\
									PFAKTOR CHAR(10),\
									MODITIME INT,\
									SUBC CHAR(10),\
									CTYPE INT " + benutzerfelder +") " + m_strDefaultCharset);
		}
		else
		{
			executeSQL("CREATE TABLE "+ prefix + tname + " (  HAENDLERID CHAR(40),\
									KUNDENNR VARCHAR(25) PRIMARY KEY,\
									LOGIN VARCHAR(255) NOT NULL,\
									PASSWORD VARCHAR(255),\
									ANMERK VARCHAR(200),\
									ANREDE VARCHAR(80),\
									VORNAME VARCHAR(80),\
									NAME VARCHAR(80),\
									FIRMA VARCHAR(80),\
									ORT VARCHAR(80),\
									PLZ VARCHAR(80),\
									STRASSE VARCHAR(80),\
									EMAIL VARCHAR(80),\
									TEL VARCHAR(80),\
									FAX VARCHAR(80),\
									LKZ VARCHAR(80),\
									RABATT CHAR(10),\
									PFAKTOR CHAR(10),\
									MODITIME INT,\
									SUBC CHAR(10),\
									CTYPE INT " + benutzerfelder +")");
		}
	} else {
		executeSQL("CREATE TABLE "+ prefix + tname + " ( HAENDLERID CHAR(40),\
									KUNDENNR CHAR(25),\
									LOGIN VARCHAR(255) NOT NULL,\
									PASSWORD VARCHAR(255),\
									ANMERK VARCHAR(200),\
									ANREDE VARCHAR(80),\
									VORNAME VARCHAR(80),\
									NAME VARCHAR(80),\
									FIRMA VARCHAR(80),\
									ORT VARCHAR(80),\
									PLZ VARCHAR(80),\
									STRASSE VARCHAR(80),\
									EMAIL VARCHAR(80),\
									TEL VARCHAR(80),\
									FAX VARCHAR(80),\
									LKZ VARCHAR(80),\
									RABATT CHAR(10),\
									PFAKTOR CHAR(10),\
									MODITIME INT,\
									SUBC CHAR(10),\
									CTYPE INT " + benutzerfelder +")");

		executeSQL("CREATE UNIQUE INDEX KDNRIDX ON "+ prefix + tname + " (KUNDENNR)");
	}
	// gleiche Logins zulassen
	executeSQL("CREATE INDEX LOGINIDX ON "+ prefix + tname + " (LOGIN)");

	if (ol2) {
		executeSQL("CREATE INDEX HAENDLERIDX ON "+ prefix +  tname + "(HAENDLERID)");
	}
*/
}

void CDatenbankErstellen::CreateTABLEWrapper(CString prefix, CString tname, BOOL ol2) {
	CDBDefTable* pTable = this->m_pDBDefines->getTableByName(tname);
	CStringArray stmts;

	if (!pTable) return;

	// Löschen, inkl. Indizes
	int nStmts = pTable->getDropStmts(stmts, (CShop::db_vendor)m_db_vend);
	for (int i = 0; i < nStmts; i++) {
		executeSQL(stmts[i]);
	}
	stmts.RemoveAll();

	// Neu anlegen, inkl. Indizes
	nStmts = pTable->getCreateStmts(stmts, (CShop::db_vendor)m_db_vend);
	for (int i = 0; i < nStmts; i++) {
		executeSQL(stmts[i]);
	}
	stmts.RemoveAll();
}

void CDatenbankErstellen::CreateITEM(CString prefix, CString tname, BOOL ol2) {
	CreateTABLEWrapper(prefix, tname, ol2);
	

	/*
	if (m_db_vend == CShop::SQLSRV) {
		executeSQL("DROP INDEX "+ prefix + tname + ".PGITEMIDX");
		executeSQL("DROP INDEX "+ prefix + tname + ".ITEMIDX");
		executeSQL("DROP INDEX "+ prefix + tname + ".PGIDIDX");
		executeSQL("DROP INDEX "+ prefix + tname + ".ITSIDIDX");
	} else {
		executeSQL("DROP INDEX PGITEMIDX ON "+ prefix + tname);
		executeSQL("DROP INDEX ITEMIDX ON "+ prefix + tname);
		executeSQL("DROP INDEX PGIDIDX ON "+ prefix + tname);
		executeSQL("DROP INDEX ITSIDIDX ON "+ prefix + tname);
	}
	executeSQL("DROP TABLE "+ prefix + tname);


	CString benutzerfelder;
	CString te1,te2,te3,te4;

	if (ol2) {
		executeSQL("DROP INDEX MERCHTEMIDX ON "+ prefix + tname);
		benutzerfelder = ",MERCHID CHAR(25) NOT NULL";
	}

	POSITION p = CItem::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = CItem::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			benutzerfelder += ", " + an->name + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
		}
		if (an->name == CString(DN_ERGAENZ1) )
			te1 = an->GetSQLType((CShop::db_vendor) m_db_vend);
		if (an->name == CString(DN_ERGAENZ2) )
			te2 = an->GetSQLType((CShop::db_vendor) m_db_vend);
		if (an->name == CString(DN_ERGAENZ3) )
			te3 = an->GetSQLType((CShop::db_vendor) m_db_vend);
		if (an->name == CString(DN_ERGAENZ4) )
			te4 = an->GetSQLType((CShop::db_vendor) m_db_vend);
		CItem::extra_attrib_name.GetNext(p);
	}


	if (m_db_vend == CShop::SQLSRV) {

	executeSQL("CREATE TABLE "+ prefix + tname + "(SID INT, PGID INT NOT NULL, ITEMID CHAR(40) NOT NULL, DESCR VARCHAR(250), PRICE CHAR(25),\
		         IMG VARCHAR(120), ZTEXT VARCHAR(255), UST CHAR(2),ERG1 " + te1 + ",ERG2 " + te2 + ",  \
				 LIST1 VARCHAR(250), LIST2 VARCHAR(250), TEMPL VARCHAR(250), DIMG VARCHAR(120), DETAIL VARCHAR(8000),\
				 ERG3 " + te3 + ", ERG4 " + te4 + ",STAFM1 CHAR(25),STAFP1 CHAR(25),STAFM2 CHAR(25),\
				 STAFP2 CHAR(25),STAFM3 CHAR(25),STAFP3 CHAR(25),STAFM4 CHAR(25),STAFP4 CHAR(25), XISLINK INT,XCREATED INT,XMODIFIED INT,SEOURL VARCHAR(250) " + benutzerfelder +")");

	} else {
		if (m_db_vend == 1){
			executeSQL("CREATE TABLE "+ prefix + tname  + "(SID INT, PGID INT NOT NULL, ITEMID CHAR(40) NOT NULL, DESCR VARCHAR(250), PRICE CHAR(25),\
		         IMG VARCHAR(120), ZTEXT VARCHAR(255), UST CHAR(2),ERG1 " + te1 + ",ERG2 " + te2 + ", \
				 LIST1 VARCHAR(250), LIST2 VARCHAR(250), TEMPL VARCHAR(250), DIMG VARCHAR(120), DETAIL LONGTEXT,\
				 ERG3 " + te3 + ", ERG4 " + te4 + ",STAFM1 CHAR(25),STAFP1 CHAR(25),STAFM2 CHAR(25),\
				 STAFP2 CHAR(25),STAFM3 CHAR(25),STAFP3 CHAR(25),STAFM4 CHAR(25),STAFP4 CHAR(25), XISLINK INT,XCREATED INT,XMODIFIED INT,SEOURL VARCHAR(250) " + benutzerfelder +") " + m_strDefaultCharset);
		}
		else
		{
			executeSQL("CREATE TABLE "+ prefix + tname  + "(SID INT, PGID INT NOT NULL, ITEMID CHAR(40) NOT NULL, DESCR VARCHAR(250), PRICE CHAR(25),\
		         IMG VARCHAR(120), ZTEXT VARCHAR(255), UST CHAR(2),ERG1 " + te1 + ",ERG2 " + te2 + ", \
				 LIST1 VARCHAR(250), LIST2 VARCHAR(250), TEMPL VARCHAR(250), DIMG VARCHAR(120), DETAIL LONGTEXT,\
				 ERG3 " + te3 + ", ERG4 " + te4 + ",STAFM1 CHAR(25),STAFP1 CHAR(25),STAFM2 CHAR(25),\
				 STAFP2 CHAR(25),STAFM3 CHAR(25),STAFP3 CHAR(25),STAFM4 CHAR(25),STAFP4 CHAR(25), XISLINK INT,XCREATED INT,XMODIFIED INT,SEOURL VARCHAR(250) " + benutzerfelder +")");
		}
	
	}

	if (!ol2) {
		executeSQL("CREATE UNIQUE INDEX PGITEMIDX ON "+ prefix + tname + "(ITEMID,PGID)");
	} else {
		// Gleiche Artikelnummer für versch. Händler
		// Artikel kommt nur einmal im Katalog vor
		executeSQL("CREATE INDEX PGITEMIDX ON "+ prefix + tname + "(MERCHID)");
		executeSQL("CREATE UNIQUE INDEX PGITEMMERIDX ON "+ prefix + tname + "(ITEMID,PGID,MERCHID)");
	}
	executeSQL("CREATE INDEX ITEMIDX ON "+ prefix +  tname + "(ITEMID)");
	executeSQL("CREATE INDEX PGIDIDX ON "+ prefix +  tname + "(PGID)");
	executeSQL("CREATE INDEX ITSIDIDX ON "+ prefix +  tname + "(SID)");
	*/
}

void CDatenbankErstellen::CreatePAGE(CString prefix, CString tname, BOOL ol2) {
	CreateTABLEWrapper(prefix, tname, ol2);

	/*CString benutzerfelder; // nur wegen Analogie zu Item

	if (ol2) {
		executeSQL("DROP INDEX MERCHTEMIDX ON "+ prefix + tname);
		benutzerfelder = ",MERCHID CHAR(25) NOT NULL";
	}

	executeSQL("DROP TABLE "+ prefix + tname);
	if (m_db_vend != CShop::ACCE97 && m_db_vend != CShop::SQLSRV) {
		if (m_db_vend == 1)
		{
			executeSQL("CREATE TABLE "+ prefix + tname + "(SID INT, PGID INT NOT NULL, PPGID INT,  DESCR LONGTEXT, TITLE VARCHAR(250),\
					ICON VARCHAR(250),  IMG VARCHAR(250), TEMPL VARCHAR(250),SEOURL  VARCHAR(250), XCREATED INT, XMODIFIED INT " + benutzerfelder + ") " + m_strDefaultCharset);
		}
		else
		{
			executeSQL("CREATE TABLE "+ prefix + tname + "(SID INT, PGID INT NOT NULL, PPGID INT,  DESCR LONGTEXT, TITLE VARCHAR(250),\
					ICON VARCHAR(250),  IMG VARCHAR(250), TEMPL VARCHAR(250),SEOURL  VARCHAR(250), XCREATED INT, XMODIFIED INT " + benutzerfelder + ")");
		}
		
	} else  {
		if (m_db_vend == CShop::SQLSRV)
				executeSQL("CREATE TABLE "+ prefix + tname + "(SID INT, PGID INT NOT NULL, PPGID INT,  DESCR VARCHAR(7800), TITLE VARCHAR(250),\
					ICON VARCHAR(250),  IMG VARCHAR(250), TEMPL VARCHAR(250),SEOURL  VARCHAR(250), XCREATED INT, XMODIFIED INT " + benutzerfelder + ")");
		else 
				executeSQL("CREATE TABLE "+ prefix + tname + "(SID INT, PGID INT NOT NULL, PPGID INT,  DESCR LONGTEXT, TITLE VARCHAR(250),\
					ICON VARCHAR(250),  IMG VARCHAR(250), TEMPL VARCHAR(250),SEOURL  VARCHAR(250), XCREATED INT, XMODIFIED INT " + benutzerfelder + ")");
	}
	
	if (!ol2) {
		executeSQL("CREATE UNIQUE INDEX PGIDIDX ON "+ prefix + tname + "(PGID)");
	} else {
		executeSQL("CREATE INDEX PGIDIDX ON "+ prefix + tname + "(PGID)");
		executeSQL("CREATE UNIQUE INDEX MERPGIDIDX ON "+ prefix + tname + "(PGID,MERCHID)");
		executeSQL("CREATE INDEX MERIDIDX ON "+ prefix + tname + "(MERCHID)");
	}*/
}

void CDatenbankErstellen::CreateSITM(CString prefix, CString tname, BOOL ol2) {
	CreateTABLEWrapper(prefix, tname, ol2);
	/*CString benutzerfelder;
	{
		POSITION p = CItem::extra_attrib_name.GetHeadPosition();
		while (p) {
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(p);
			if(an->use_in_subitems) {
				if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
					benutzerfelder += ", " + an->name + " " + an->GetSQLType();
				}
			}
			CItem::extra_attrib_name.GetNext(p);
		}
	}

	executeSQL("DROP TABLE "+ prefix + tname);

	if (ol2) {
		executeSQL("DROP INDEX MERCHTEMIDX ON "+ prefix + tname);
		benutzerfelder += ",MERCHID CHAR(25) NOT NULL";
	}

	if (m_db_vend != CShop::ACCE97) {
		if (m_db_vend == 1)
		{
			executeSQL("CREATE TABLE "+ prefix + tname + "(SID INT, ITEMID CHAR(40), MITEMID CHAR(40) NOT NULL, PRICE CHAR(25), DESCR VARCHAR(250), XCREATED INT, XMODIFIED INT"
			+ benutzerfelder + ") " + m_strDefaultCharset);
		}
		else
		{
			executeSQL("CREATE TABLE "+ prefix + tname + "(SID INT, ITEMID CHAR(40), MITEMID CHAR(40) NOT NULL, PRICE CHAR(25), DESCR VARCHAR(250), XCREATED INT, XMODIFIED INT"
			+ benutzerfelder + ")");
		}
		
	} else  {
		executeSQL("CREATE TABLE "+ prefix +  tname + "(SID INT, ITEMID CHAR(40), MITEMID CHAR(40) NOT NULL, PRICE CHAR(25), DESCR VARCHAR(250), XCREATED INT, XMODIFIED INT"
			+ benutzerfelder + ")");
	}

	if (!ol2) {
		executeSQL("CREATE UNIQUE INDEX SITEMIDX ON "+ prefix +  tname + "(ITEMID)");
	} else {
		executeSQL("CREATE UNIQUE INDEX SITEMIDX ON "+ prefix +  tname + "(ITEMID,MERCHID)");
		executeSQL("CREATE INDEX MERCHTEMIDX ON "+ prefix +  tname + "(MERCHID)");
	}

	executeSQL("CREATE INDEX MITEMIDX ON "+ prefix +  tname + "(MITEMID)");*/
}

void CDatenbankErstellen::CreatePSCAT(CString prefix, CString tname, BOOL ol2) {
	CreateTABLEWrapper(prefix, tname, ol2);
	/*
	CString ol_sql;
	
	executeSQL("DROP TABLE " + prefix + tname);

	if (ol2)
		ol_sql= ", MERCHID CHAR(25) NOT NULL";

		
	// DESCR ist auch TEMPLATE2 für WK etc.
	if (m_db_vend == 1)
	{
		executeSQL("CREATE TABLE "+ prefix + tname + " (PGID INT NOT NULL, SCID INT NOT NULL, TEMPL VARCHAR(250),\
										DESCR VARCHAR(250), TITLE VARCHAR(250) " + ol_sql + ") " + m_strDefaultCharset);
	}
	else
	{
		executeSQL("CREATE TABLE "+ prefix +  tname + " (PGID INT NOT NULL, SCID INT NOT NULL, TEMPL VARCHAR(250),\
										DESCR VARCHAR(250), TITLE VARCHAR(250) " +  ol_sql + ")");
	}

	if (ol2) {
		executeSQL("CREATE UNIQUE INDEX PSCATPKOL ON "+ prefix +  tname + " (PGID,SCID,MERCHID)");
	}
	executeSQL("CREATE UNIQUE INDEX PSCATPK ON "+ prefix + tname + " (PGID,SCID)");
	executeSQL("CREATE INDEX PGIDX ON "+ prefix +  tname + " (PGID)");
	executeSQL("CREATE INDEX SCIDIDX ON "+ prefix +  tname + " (SCID)");*/
}

void CDatenbankErstellen::CreateISCAT(CString prefix, CString tname) {
	CreateTABLEWrapper(prefix, tname, false);
	/*
	CString benutzerfelder ="";

	executeSQL("DROP TABLE " + prefix + tname);

	POSITION p = CItemEx::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(p);
		benutzerfelder += ", " + an->name + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
		CItemEx::extra_attrib_name.GetNext(p);
	}
	if (m_db_vend == 1)
	{
		executeSQL("CREATE TABLE "+ prefix + tname + "( ITEMID CHAR(40) NOT NULL,\
									SCID INT NOT NULL,\
									MODI INT,\
									BESTNR	CHAR(25),\
									PGID INT NOT NULL,\
									PRICE CHAR(25),\
									STAFM1 CHAR(10),STAFP1 CHAR(25),\
                                    STAFM2 CHAR(10),STAFP2 CHAR(25),\
                                    STAFM3 CHAR(10),STAFP3 CHAR(25),\
                                    STAFM4 CHAR(10),STAFP4 CHAR(25) " + benutzerfelder + ") " + m_strDefaultCharset);
	}
	else
	{
		executeSQL("CREATE TABLE "+ prefix + tname + "( ITEMID CHAR(40) NOT NULL,\
										SCID INT NOT NULL,\
										MODI INT,\
										BESTNR	CHAR(25),\
										PGID INT NOT NULL,\
										PRICE CHAR(25),\
										STAFM1 CHAR(10),STAFP1 CHAR(25),\
										STAFM2 CHAR(10),STAFP2 CHAR(25),\
										STAFM3 CHAR(10),STAFP3 CHAR(25),\
										STAFM4 CHAR(10),STAFP4 CHAR(25) " + benutzerfelder + ")");

	}
	executeSQL("CREATE UNIQUE INDEX ISCATPK ON "+ prefix + tname + "(ITEMID,SCID,PGID)");
	executeSQL("CREATE INDEX ITEMIDX ON "+ prefix + tname + "(ITEMID)");
	executeSQL("CREATE INDEX SCIDIDX ON "+ prefix + tname + "(SCID)");
	executeSQL("CREATE INDEX PGIDIDX ON "+ prefix + tname + "(PGID)");*/
}




void CDatenbankErstellen::CreateSITSCAT(CString prefix, CString tname, BOOL ol2) {
	CreateTABLEWrapper(prefix, tname, ol2);
	/*
	CString ol_sql;
	
	if (ol2)
		ol_sql= ", MERCHID CHAR(25) NOT NULL";

	executeSQL("DROP TABLE "+ prefix + tname);
	if(m_db_vend == 1)
	{
		executeSQL("CREATE TABLE "+ prefix + tname + "(SID INT NOT NULL, ITEMID CHAR(40) NOT NULL, SCID INT NOT NULL, PRICE CHAR(25), DESCR VARCHAR(250)" + ol_sql +" ) " + m_strDefaultCharset);
	}
	else
	{
		executeSQL("CREATE TABLE "+ prefix + tname + "(SID INT NOT NULL, ITEMID CHAR(40) NOT NULL, SCID INT NOT NULL, PRICE CHAR(25), DESCR VARCHAR(250)" + ol_sql + " )");
	}
	if (ol2) {
		executeSQL("CREATE INDEX MERCHTEMIDX ON "+ prefix +  tname + "(MERCHID,ITEMID,SCID)");
	}
	executeSQL("CREATE UNIQUE INDEX SITSCATPK ON "+ prefix + tname + "(ITEMID,SCID)");*/
}


void CDatenbankErstellen::CreateKIP(CString prefix, CString tname) {


	CreateTABLEWrapper(prefix, tname, false);

	/*
	executeSQL("CREATE TABLE "+ prefix + tname + " (\
						ITEMID CHAR(40) NOT NULL,\
						KUNDENNR CHAR(25) NOT NULL,\
						PRICE CHAR(25),\
						STAFM1 CHAR(10),STAFP1 CHAR(25),\
						STAFM2 CHAR(10),STAFP2 CHAR(25),\
						STAFM3 CHAR(10),STAFP3 CHAR(25),\
						STAFM4 CHAR(10),STAFP4 CHAR(25))");

	executeSQL("CREATE UNIQUE INDEX KIPPK ON "+ prefix + tname + "(ITEMID,KUNDENNR)");
	executeSQL("CREATE INDEX ITEMIDX ON "+ prefix + tname + "(ITEMID)");
	executeSQL("CREATE INDEX KUNDENNRIDX ON "+ prefix + tname + "(KUNDENNR)"); */

}



void CDatenbankErstellen::OnClear() 
{
	m_ctrlInfo.SetWindowText("");
}

BOOL CDatenbankErstellen::OnInitDialog() 
{
	m_sqlscriptanzg = m_sqlfile;

	CDialog::OnInitDialog();
	
	SetWindowText("DB anlegen [" + *pdb_name + "]");

	if ( ((CIstoolApp*) AfxGetApp())->AutoFlag ) 
		SetTimer(1, 1500, NULL); // OnScript automatisch auslösen

	if (pdb_name->IsEmpty()) {	/* Noch keine DB eingetragen */
		GetDlgItem(IDC_SCRIPT)->EnableWindow(FALSE);
		GetDlgItem(IDC_CLEAR)->EnableWindow(FALSE);
	}


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CDatenbankErstellen::OnTimer(UINT nIDEvent) 
{
	CDialog::OnTimer(nIDEvent);
	KillTimer(1); // Falls Ausführung des Scriptes länger als 1,5 sek. dauern würde, hätten wir ein Problem...
	OnScript();	
	OnOK();
}

void CDatenbankErstellen::AddInfoLine(CString line, BOOL bBoldRed)
{
	line += "\r\n";
	m_ctrlInfo.SetSel(m_ctrlInfo.GetTextLengthEx(GTL_USECRLF), m_ctrlInfo.GetTextLengthEx(GTL_USECRLF));
	if (bBoldRed)
	{	// stelle Text rot und fett dar
		CHARFORMAT2 cf;
		cf.dwMask = CFM_BOLD | CFM_COLOR;
		cf.dwEffects = CFE_BOLD;
		cf.crTextColor = RGB(255,0,0);
		m_ctrlInfo.SetSelectionCharFormat(cf);
	}
	// Text einfügen
	m_ctrlInfo.ReplaceSel(line);
	// Cursor ans Ende setzen
	m_ctrlInfo.SetSel(m_ctrlInfo.GetTextLengthEx(GTL_USECRLF), m_ctrlInfo.GetTextLengthEx(GTL_USECRLF));
}

BOOL CDatenbankErstellen::PreTranslateMessage(MSG* pMsg)
{
	// Kontextmenü darstellen
	if (pMsg->message == WM_RBUTTONUP) {
		CPoint test = (CPoint)pMsg->pt;
		CRect rect;
		m_ctrlInfo.GetWindowRect(&rect);
		if (rect.PtInRect(test))
		{
			// Menü erstellen
			CMenu contextMenu;
			CMenu popMenu;
			VERIFY(contextMenu.CreateMenu());
			VERIFY(popMenu.CreatePopupMenu());
			popMenu.AppendMenu(MF_STRING, IDC_DB_COPY, (LPCSTR)"Kopieren");
			contextMenu.AppendMenu(MF_POPUP, (UINT) popMenu.m_hMenu, "Kontext");

			// Anzeigen
 			contextMenu.GetSubMenu(0)->TrackPopupMenu(TPM_RIGHTBUTTON| TPM_LEFTBUTTON ,test.x, test.y,this);
		}
		
	}

	return CDialog::PreTranslateMessage(pMsg);
}

// Wird vom Kontextmenü aufgerufen
void CDatenbankErstellen::OnCopy() 
{
	m_ctrlInfo.Copy();
}


void CDatenbankErstellen::FillGlobals(CString prefix) {
	CStringArray stmts;
	int nStmts = this->m_pDBDefines->getInsertStmtsGLOBAL(stmts);
	for (int i = 0; i < nStmts; i++) {
		this->executeSQL(stmts[i]);
	}
}

void CDatenbankErstellen::OnBnClickedSQLScript()
{
	CFileDialogs fd;
	CString m_VorlagenVerz = pISTOOLDOC->m_shop.m_Catalog;
	fd.DoDlgSQL(m_VorlagenVerz,&m_sqlfile);

	m_sqlscriptanzg = m_sqlfile;
	UpdateData(FALSE);
}

void CDatenbankErstellen::userdef_sql(CString name_sqlfile) {

	CStdioFile sqlfile;
	if (sqlfile.Open( name_sqlfile, CFile::modeRead | CFile::typeText )) {
		CString buf, sqlstr;

		while (sqlfile.ReadString( buf )) {
			if (buf.Left(1) == CString("#")) continue; //Kommentar
			if (buf.GetLength() <= 1) continue; //Leerzeile

			sqlstr += " " + buf;
			int start = 0;
			start = buf.Find(";",0);
			if (start + 3 > buf.GetLength()) { // Semikolon am Ende der Zeile
				executeSQL(sqlstr);
				sqlstr = "";
			}
		};
		sqlfile.Close();
	}
};	


void CDatenbankErstellen::OnBnClickedDelscript()
{
	m_sqlfile = "";
	m_sqlscriptanzg = m_sqlfile;
	UpdateData(FALSE);
}

