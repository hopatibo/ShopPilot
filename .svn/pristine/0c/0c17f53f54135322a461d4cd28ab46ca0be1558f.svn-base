#pragma once
#include "afxwin.h"


// CDatenbank_Config_dlg-Dialogfeld

class CDatenbank_Config_dlg : public CDialog
{
	DECLARE_DYNAMIC(CDatenbank_Config_dlg)

public:
	CDatenbank_Config_dlg(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CDatenbank_Config_dlg();

// Dialogfelddaten
	enum { IDD = IDD_DATENBANK_CONFIG_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CString m_dbname;
	CString m_dbuser;
	CString m_dbpassword;
	CString m_driver;
	CString m_mdbfile;
	CString m_dsnstr;
	CString m_dsnstrinklpass;
	int m_db_vend;
	BOOL m_ODBC;
	BOOL m_Gateway;
	afx_msg void OnBnClickedOdbc();
	afx_msg void OnBnClickedSelect();
	afx_msg void OnBnClickedSelect2();
	afx_msg void OnBnClickedOdbc2();
	afx_msg void OnBnClickedOdbc3();
	virtual BOOL OnInitDialog();
	CComboBox ctldrivers;
	afx_msg void OnCbnSelchangeDriver();
	afx_msg void OnBnClickedDsnbearbeiten();
};
