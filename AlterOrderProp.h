#pragma once

// CAlterOrderProp-Dialogfeld

class CAlterOrderProp : public CDialog
{
	DECLARE_DYNCREATE(CAlterOrderProp)

public:
	CAlterOrderProp(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CAlterOrderProp();


// Dialogfelddaten
	enum { IDD = IDD_ALTER_ORDER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

public:
	CString v_schritt1;
	CString v_schritt2;
	CString m_mailhaendler;
	CString m_mailkunde;
	CString m_betreff;
	CString m_actiontempl;
	CString v_schritt4;

	afx_msg void OnVorlAusw1();
	afx_msg void OnVorlAusw2();
	afx_msg void OnVorlAusw3();
	afx_msg void OnVorlAusw4();
	afx_msg void OnVorlAusw5();
	afx_msg void OnVorlAusw6();
	afx_msg void OnBnClickedEdit1();
	afx_msg void OnBnClickedEdit2();
	afx_msg void OnBnClickedEdit3();
	afx_msg void OnBnClickedEdit4();
	afx_msg void OnBnClickedEdit5();
	afx_msg void OnBnClickedEdit6();
};
