#ifndef OD_BULKSET_H_
#define OD_BULKSET_H_

#define MAX_TEXT_LEN 4096*8 // This is about as much as will fit in UI

#include "DBDef.h"

/////////////////////////////////////////////////////////////////////////////
// CBulkRecordsetMod recordset

class CBulkRecordsetMod : public CRecordset
{
public:
	CBulkRecordsetMod(CDBDef* pDatabase = NULL);
	DECLARE_DYNAMIC(CBulkRecordsetMod)

// Operations
public:
	virtual BOOL Open(UINT nOpenType = AFX_DB_USE_DEFAULT_TYPE,
		LPCTSTR lpszSQL = NULL, DWORD dwOptions = useMultiRowFetch);

	virtual BOOL RowsetUpdate(WORD wRow, WORD wLockType = SQL_LOCK_NO_CHANGE);
	virtual BOOL RowsetAdd(WORD wRow, WORD wLockType = SQL_LOCK_NO_CHANGE);
	virtual BOOL RowsetDelete(WORD wRow, WORD wLockType = SQL_LOCK_NO_CHANGE);

// Implemenation
public:
	BOOL ValidateMod(WORD wRow, WORD wExpectedStatus);
};

/////////////////////////////////////////////////////////////////////////////
// CDynamicod_bulkset recordset

class CDynamicBulkset : public CBulkRecordsetMod
{
public:
	CDynamicBulkset(CDBDef* pDatabase = NULL);
	DECLARE_DYNAMIC(CDynamicBulkset)

	virtual void Close();

// Attributes
	int m_nAllocatedFields;
	void** m_ppvData;    // allocate dynamically to nColumns later
	void** m_ppvLengths; // allocate dynamically to nColumns later
	CString convert(CString in, int mode);
// Overridables
	virtual void DoBulkFieldExchange(CFieldExchange* pFX);
	virtual void CheckRowsetError(RETCODE nRetCode);
};

#pragma once
#include "afxwin.h"
#include "stdafx.h"
#include "resource.h"

// COD_convert-Dialogfeld
#define COD_NODELCRLF		2
#define COD_REPLCRLF		4
#define COD_OEM2ANSI		8
#define COD_HTMLENTITIES	16
#define COD_UTF82ANSI		32
#define COD_NULL2EMPTYSTR   64

class COD_convert : public CDialog
{
	DECLARE_DYNAMIC(COD_convert)

public:
	COD_convert(int mode, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~COD_convert();
	int mode;

// Dialogfelddaten
	enum { IDD = IDD_OD_CONVERT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	BOOL m_dos2ansi;
	BOOL m_nodelcrlf;
	BOOL m_replcrlf;
	BOOL m_htmlentities;
	virtual BOOL OnInitDialog();
protected:
	virtual void OnOK();
public:
	BOOL m_utf82ansi;
	BOOL m_null2emptystr;
};
#endif