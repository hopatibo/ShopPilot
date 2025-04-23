#pragma once
#include "afxwin.h"

// CFindReplaceItems-Dialogfeld

class CItem;
class CIstoolDoc;
class CItemList;
class CFindReplaceItems : public CDialog
{
	DECLARE_DYNAMIC(CFindReplaceItems)

public:
	CFindReplaceItems(CItemList* pItems, bool bAllItems, 
		CIstoolDoc* pDoc,	CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CFindReplaceItems();

// Dialogfelddaten
	enum { IDD = IDD_DLG_FINDREPLACE_ITEMS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	DECLARE_MESSAGE_MAP()
	void ShowContextHelp(CWnd* pWnd, POINT pt, int iCtrlID);
public:
	virtual BOOL OnInitDialog();
protected:
	CString m_strSearchterm;
	CString m_strReplaceterm;
	CComboBox m_comboFields;
	BOOL m_bEmptyfields;
	BOOL m_bCaseSensitive;
	BOOL m_bMultireplace;
	BOOL m_bSubstr;
	CIstoolDoc* m_pDoc;
	
	CStringList m_variantcols;

	CItemList* m_pItems;

public:
	int m_iSelection;
	afx_msg void OnBnClickedOk();
	void Replace(void);

	CString GetItemVal(CObject* pObj); // Kann Objekte vom Typ CItem und CSubItem verarbeiten
	void SetItemVal(CObject* pObj, CString newVal); // Kann Objekte vom Typ CItem und CSubItem verarbeiten
	BOOL m_bSetAlways;

	afx_msg void OnBnClickedCheckSetalways();
	afx_msg void OnBnClickedCheckSubstr();
	afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
	BOOL m_use_variants;
	BOOL m_onlyvariants;
};
