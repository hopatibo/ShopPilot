#pragma once


// CInputBox-Dialogfeld

class CInputBox : public CDialog
{
	DECLARE_DYNAMIC(CInputBox)

public:
	CInputBox(CString *pTextOut, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CInputBox();

private:
	CString* m_pTextOut;

public:

// Dialogfelddaten
	enum { IDD = IDD_INPUT_BOX };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual INT_PTR DoModal();
	afx_msg void OnBnClickedOk();
};
