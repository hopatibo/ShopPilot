#pragma once

class CDBDefines;

// CBddOrderDlg-Dialogfeld

class CBddOrderDlg : public CDialog
{
	DECLARE_DYNAMIC(CBddOrderDlg)

public:
	CBddOrderDlg(CIstoolDoc* pd, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CBddOrderDlg();

	CString Value;
	CIstoolDoc *pdoc;
// Dialogfelddaten
	enum { IDD = IDD_BDD_DLG };
	CListBox	m_namenliste;
	CString	m_name;
	CComboBox	m_datatype;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnNamenhinzu();
	afx_msg void OnNamenLoeschen();
	virtual void OnOK();

	void extra_attrib_change_typ (CCatAttribName *a_change, POSITION p_change);
	void extra_attrib_new(CCatAttribName *an);
	CDBDefines* m_pDBDefines; 

};
