#pragma once


// CImportAssDlg-Dialogfeld

class CImportAssDlg : public CDialog
{
	DECLARE_DYNAMIC(CImportAssDlg)

public:
	CImportAssDlg(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CImportAssDlg();

	int m_mode;		// Importmodus (1/0)
	CString m_strNeu;
	CString m_strUpdate;

// Dialogfelddaten
	enum { IDD = IDD_DLG_IMPORTASSISTENT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedRadio2();
	virtual BOOL OnInitDialog();
};
