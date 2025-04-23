#pragma once


// CWaehrungIDDlg-Dialogfeld
class CWaehrungList;
class CWaehrungIDDlg : public CDialog
{
	DECLARE_DYNAMIC(CWaehrungIDDlg)

public:
	CWaehrungIDDlg(int curID, CWaehrungList* pList, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CWaehrungIDDlg();

// Dialogfelddaten
	enum { IDD = IDD_WAEHRUNG_ID_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	
private:
	CWaehrungList* m_pList;
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	int m_id;
	int m_startid;
};
