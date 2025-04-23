#pragma once

class CUserData;
class CUserDataList;
// CResetUserid-Dialogfeld

class CResetUserid : public CDialog
{
	DECLARE_DYNAMIC(CResetUserid)

public:
	CResetUserid(CString strOldUserid, CUserDataList *pUsers, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CResetUserid();

// Dialogfelddaten
	enum { IDD = IDD_RESET_USERID };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CString m_strOld;
	CString m_strNew;
protected:
	CUserDataList* m_pUsers;
public:
	afx_msg void OnBnClickedOk();
	bool IsValidUserid(void);
	CString GetNewUserid(void);
};
