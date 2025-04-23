
#include "stdafx.h"
#include "od_bulkset.h"
#include "util.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBulkRecordsetMod

IMPLEMENT_DYNAMIC(CBulkRecordsetMod, CRecordset)

CBulkRecordsetMod::CBulkRecordsetMod(CDBDef* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CBulkRecordsetMod)
	//}}AFX_FIELD_INIT
	m_nDefaultType = dynaset;
	SetRowsetSize(1); 
}


BOOL CBulkRecordsetMod::Open(UINT nOpenType,
	LPCTSTR lpszSQL, DWORD dwOptions)
{
	ASSERT(dwOptions & useMultiRowFetch);
	return CRecordset::Open(nOpenType, lpszSQL, dwOptions);
}

BOOL CBulkRecordsetMod::RowsetUpdate(WORD wRow, WORD wLockType)
{
	ASSERT(wRow >= 0 && wRow <= GetRowsetSize());

	RETCODE nRetCode;
	AFX_ODBC_CALL(::SQLSetPos(m_hstmt, wRow, SQL_UPDATE, wLockType));

	return ValidateMod(wRow, SQL_ROW_UPDATED);
}

BOOL CBulkRecordsetMod::RowsetAdd(WORD wRow, WORD wLockType)
{
	// User may allocate an extra row buffer for the Add
	// (if user adds more than 1, must override)
	ASSERT(wRow >= 0 && wRow <= GetRowsetSize() + 1);

	RETCODE nRetCode;
	AFX_ODBC_CALL(::SQLSetPos(m_hstmt, wRow, SQL_ADD, wLockType));

	return ValidateMod(wRow, SQL_ROW_ADDED);
}

BOOL CBulkRecordsetMod::RowsetDelete(WORD wRow, WORD wLockType)
{
	ASSERT(wRow >= 0 && wRow <= GetRowsetSize());

	RETCODE nRetCode;
	AFX_ODBC_CALL(::SQLSetPos(m_hstmt, wRow, SQL_DELETE, wLockType));

	return ValidateMod(wRow, SQL_ROW_DELETED);
}

BOOL CBulkRecordsetMod::ValidateMod(WORD wRow, WORD wExpectedStatus)
{
	BOOL bReturn = TRUE;

	if (wRow != 0)
		bReturn = GetRowStatus(wRow) == wExpectedStatus;
	else
	{
		for (WORD wNum = 1; wNum <= GetRowsetSize(); wNum++)
		{
			// If any row status not expected, then validate fails
			if (GetRowStatus(wNum) != wExpectedStatus)
				bReturn = FALSE;
		}
	}

	return bReturn;
}

/////////////////////////////////////////////////////////////////////////////
// CDynamicBulkSet

IMPLEMENT_DYNAMIC(CDynamicBulkset, CBulkRecordsetMod)

CDynamicBulkset::CDynamicBulkset(CDBDef* pdb)
	: CBulkRecordsetMod(pdb)
{
	m_nDefaultType = dynaset;
	m_nAllocatedFields = 0;

	m_ppvData = NULL;
	m_ppvLengths = NULL;
}

void CDynamicBulkset::Close()
{
	CRecordset::Close();

	delete [] m_ppvData;
	delete [] m_ppvLengths;
}

void CDynamicBulkset::DoBulkFieldExchange(CFieldExchange* pFX)
{
	// Allocate the buffer
	if (pFX->m_nOperation == CFieldExchange::AllocMultiRowBuffer &&
		m_nAllocatedFields == 0)
	{
		// get the field count
		m_ppvData = new void*[GetODBCFieldCount()];
		memset(m_ppvData, 0, sizeof(void*) * GetODBCFieldCount());
		m_ppvLengths = new void*[GetODBCFieldCount()];
		memset(m_ppvLengths, 0, sizeof(void*) * GetODBCFieldCount());

		m_nAllocatedFields = GetODBCFieldCount();
		m_nFields = m_nAllocatedFields;
	}

	// Should never get to here without field buffer allocation
	ASSERT(m_nAllocatedFields != 0);

	pFX->SetFieldType(CFieldExchange::outputColumn);
	for (int nNum = 0; nNum < GetODBCFieldCount(); nNum++)
	{
		RFX_Text_Bulk(pFX, _T("Dummy"), (LPSTR*)&m_ppvData[nNum],
			(long**)&m_ppvLengths[nNum], MAX_TEXT_LEN);
	}
}

void CDynamicBulkset::CheckRowsetError(RETCODE nRetCode)
{
	// Always IGNORE data truncated warnings, as the code
	// purposely truncates text to 40 chars...

	if (nRetCode == SQL_SUCCESS_WITH_INFO)
	{
		CDBException e(nRetCode);
		// Build the error string but don't send nuisance output to TRACE window
		e.BuildErrorString(m_pDatabase, m_hstmt, FALSE);

		if (e.m_strStateNativeOrigin.Find(_T("State:01004")) >= 0)
		{
			// Do nothing here for this app
		}
		else if (e.m_strStateNativeOrigin.Find(_T("State:01S01")) >= 0)
		{
			e.Empty();
			TRACE0("Error: fetching row from server.\n");
			ThrowDBException(AFX_SQL_ERROR_ROW_FETCH);
		}
		else
		{
#ifdef _DEBUG
			// Not a truncation or row fetch warning so send debug output
			if (afxTraceFlags & traceDatabase)
			{
				TRACE0("Warning: ODBC Success With Info, ");
				e.TraceErrorMessage(e.m_strError);
				e.TraceErrorMessage(e.m_strStateNativeOrigin);
			}
#endif // _DEBUG
		}
	}
	else if (!Check(nRetCode))
		ThrowDBException(nRetCode);
}

CString CDynamicBulkset::convert(CString result, int mode) {
	if (mode & COD_REPLCRLF) {
		result.Replace("\r\n","<br>\r\n");
	} 
	if (mode & COD_NODELCRLF) {// CR und LF quoten
		result.Replace("\r","\\r");
		result.Replace("\n","\\n");
	} else { // CR und LF entfernen
		result.Replace("\r","");
		result.Replace("\n","");
	}
	if (mode & COD_OEM2ANSI) { // DOS Zeichensatz konvertieren
		result.OemToAnsi();
	}
	if (mode & COD_HTMLENTITIES) { // HTML Entities -> Latin1
		result = CUtil::HTMLEntities2Latin1(result);
	}
	if (mode & COD_UTF82ANSI) { // HTML Entities -> Latin1
		result = CUtil::Utf82Ansi(result);
	}
	if (mode & COD_NULL2EMPTYSTR) { // NULL Durch Leerstring ersetezen
		result.Replace("!_!NULL","!_!");
	}
	return result;
}


// OD_convert.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include ".\od_bulkset.h"


// COD_convert-Dialogfeld

IMPLEMENT_DYNAMIC(COD_convert, CDialog)
COD_convert::COD_convert(int mode, CWnd* pParent /*=NULL*/)
	: CDialog(COD_convert::IDD, pParent)
	, m_dos2ansi(FALSE)
	, m_nodelcrlf(FALSE)
	, m_utf82ansi(FALSE)
	, m_null2emptystr(FALSE)
{
	this->mode = mode;
}

COD_convert::~COD_convert()
{
}

void COD_convert::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_DOS2ANSI, m_dos2ansi);
	DDX_Check(pDX, IDC_NODELCRLF, m_nodelcrlf);
	DDX_Check(pDX, IDC_RELPLCRLF, m_replcrlf);
	DDX_Check(pDX, IDC_HTMLENTITIES, m_htmlentities);	
	DDX_Check(pDX, IDC_UTF82ANSI, m_utf82ansi);
	DDX_Check(pDX, IDC_NULL2EMPTYSTR, m_null2emptystr);
}


BEGIN_MESSAGE_MAP(COD_convert, CDialog)
END_MESSAGE_MAP()


// COD_convert-Meldungshandler



BOOL COD_convert::OnInitDialog()
{
	CDialog::OnInitDialog();
	// alte Belegung vor 2.20.01.e umwandlen 
	if (mode == 1) mode = COD_REPLCRLF;

	if (mode & COD_NODELCRLF)
		m_nodelcrlf = TRUE;
	if (mode & COD_REPLCRLF)
		m_replcrlf = TRUE;
	if (mode & COD_OEM2ANSI)
		m_dos2ansi = TRUE;
	if (mode & COD_HTMLENTITIES)
		m_htmlentities = TRUE;
	if (mode & COD_UTF82ANSI)
		m_utf82ansi = TRUE;
	if (mode & COD_NULL2EMPTYSTR)
		m_null2emptystr = TRUE;

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void COD_convert::OnOK()
{
	mode = 0;
	UpdateData(TRUE);
	if (m_nodelcrlf)
		mode +=  COD_NODELCRLF;
	if (m_replcrlf)
		mode += COD_REPLCRLF;
	if (m_dos2ansi)
		mode += COD_OEM2ANSI;
	if (m_htmlentities)
		mode += COD_HTMLENTITIES;
	if (m_utf82ansi)
		mode += COD_UTF82ANSI;
	if (m_null2emptystr)
		mode += COD_NULL2EMPTYSTR;

	CDialog::OnOK();
}
