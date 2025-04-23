// ItemDlg.h : header file
//
#ifndef _ITEMDLG_H_
#define _ITEMDLG_H_
/////////////////////////////////////////////////////////////////////////////
// CItemDlg dialog
class CItem;

class CItemDlg : public CDialog
{
// Construction
public:
	CString m_VorlagenVerz;
	CItem* item;
	CItemDlg(CItem* p,int myID = IDD, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CItemDlg)
	enum { IDD = IDD_ARTIKEL };
	CComboBox	m_steuersatz;
	CString	m_description;
	CString	m_idnr;
	CString	m_picture;
	CString	m_price;
	CString	m_ergaenz1;
	CString	m_ergaenz2;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CItemDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CItemDlg)
	virtual void OnCancel();
	virtual void OnOK();
	afx_msg void OnBildAusw();
	afx_msg void OnEditbild();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
#endif