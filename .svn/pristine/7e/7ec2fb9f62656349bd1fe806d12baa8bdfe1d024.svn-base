#include "afxwin.h"
#if !defined(AFX_DATENBANKERSTELLEN1_H__BF4DAAF0_E162_11D3_8D32_004854639876__INCLUDED_)
#define AFX_DATENBANKERSTELLEN1_H__BF4DAAF0_E162_11D3_8D32_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DatenbankErstellen1.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDatenbankErstellen 

class CIstoolDoc;
class CDBDefines;

#define IDC_DB_COPY	  25



class CDatenbankErstellen : public CDialog
{
// Konstruktion
public:
	int executeSQL(CString stmt);
	CDatenbankErstellen(CIstoolDoc *doc, CString *db_name, int dbtype, CWnd* pParent = NULL);   // Standardkonstruktor
	~CDatenbankErstellen();
	CDBDef m_Database;
	CString	* pdb_name;
	CIstoolDoc* pdoc;

	BOOL m_bDBCreated;

	BOOL OpenDB();
	BOOL ExistsTable(CString name);
	CDBDefines* m_pDBDefines;
	

	void CreateTABLEWrapper(CString prefix, CString tname, BOOL ol2);
	void CreateITEM(CString prefix, CString tname,BOOL ol2);
	void CreatePAGE(CString prefix, CString tname,BOOL ol2);
	void CreateSITM(CString prefix, CString tname, BOOL ol2);
	void CreateLIST(CString prefix, CString tname, BOOL ol2);
	void CreateISCAT(CString prefix, CString tname);
	void CreatePSCAT(CString prefix, CString tname,BOOL ol2);
	void CreateSITSCAT(CString prefix, CString tname,BOOL ol2);
	void CreateADR(CString prefix, CString tname, BOOL ol2);
	void CreateUSR(CString prefix, CString tname, BOOL ol2);
	void CreateORDERS(CString prefix);
	void CreateOLIST(CString prefix);
	void CreateUSRDYN(CString prefix);
	void CreateNOTIFY(CString prefix);
	void CreateSTATICURLS(CString prefix, CString tname);
	void CreateKIP(CString prefix, CString tname);

	void FillGlobals(CString prefix);

	void userdef_sql(CString m_sqlfile);
	
	void CreateSHOPLOG(CString prefix, CString tname); 

	int count_ok;
	int count_err;
	int count_test;
	int m_db_vend;

	CString m_strDefaultCharset;

	CString m_sqlfile;

// Dialogfelddaten
	//{{AFX_DATA(CDatenbankErstellen)
	enum { IDD = IDD_DATENBANK_ERSTELLEN };
	
	//}}AFX_DATA
//CString	m_info;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CDatenbankErstellen)
	public:
	virtual int DoModal();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CDatenbankErstellen)
	afx_msg void OnScript();
	afx_msg void OnWechseln();
	afx_msg void OnClear();
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	afx_msg void OnCopy();
	DECLARE_MESSAGE_MAP()
public:
	CRichEditCtrl m_ctrlInfo;
	void AddInfoLine(CString line, BOOL bBoldRed = FALSE);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedSQLScript();
	CString m_sqlscriptanzg;
	afx_msg void OnBnClickedDelscript();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_DATENBANKERSTELLEN1_H__BF4DAAF0_E162_11D3_8D32_004854639876__INCLUDED_
