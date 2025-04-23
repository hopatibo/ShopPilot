#pragma once


// CDatenban_Config_Ext_Dlg-Dialogfeld

class CDatenban_Config_Ext_Dlg : public CDialog
{
	DECLARE_DYNAMIC(CDatenban_Config_Ext_Dlg)

public:
	CDatenban_Config_Ext_Dlg(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CDatenban_Config_Ext_Dlg();

// Dialogfelddaten
	enum { IDD = IDD_DATENBANK_CONFIG_EXT_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CString m_dsnstr;
	afx_msg void OnBnClickedButton1();
};
