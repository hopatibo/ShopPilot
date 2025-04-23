#pragma once


// COrderSUEW-Dialogfeld

class COrderSUEW : public CDialog
{
	DECLARE_DYNAMIC(COrderSUEW)

public:
	COrderSUEW(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~COrderSUEW();

// Dialogfelddaten
	enum { IDD = IDD_ORDER_SUEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CString m_user_id;
	CString m_project_id;
	CString m_password;
	CString m_hash;
	CString m_password_benach;
};
