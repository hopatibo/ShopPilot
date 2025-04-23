#pragma once
#include "afxcmn.h"
#include "resize.h"

class od_selected_attrib;
class od_selected_attrib_list;
class CIstoolDoc;

class od_tabattrib_mapping : public CResizeDialog
{
	//DECLARE_DYNAMIC(od_tabattrib_mapping)

public:
	od_tabattrib_mapping(
		CString dlgTitle, 
		CStringList* pCols, 
		od_selected_attrib_list* pAttribs,
		CWnd* pParent =NULL
	);   // Standardkonstruktor
	virtual ~od_tabattrib_mapping();

	enum { IDD = IDD_OD_TABATTRIB_MAPPING };

protected:
	CBitmapButton				m_btnEdit;
	CBitmap						m_bmpEdit, m_bmpZuord, m_bmpLoesch;
	//CIstoolDoc*				m_pDoc;
	CStringList*				m_pDBCols;
	od_selected_attrib_list*	m_pAttribs;
	//od_selected_attrib*		m_pAttribs;
	CImageList					m_imglist;
	CString						m_strTitle;

	void buildLists();
	void buildListDBCols();
	void buildListAttribs();
	void updateCheckboxes();
	void updateButtons();
	int automapFields(BOOL bTestOnly = FALSE);

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CListCtrl m_ctrlDBCols;
	CListCtrl m_ctrlAttribs;
	afx_msg void OnBnClickedBtnMapto();
	afx_msg void OnBnClickedBtnMapdel();
	afx_msg void OnBnClickedBtnMapedit();
	afx_msg void OnLvnItemchangedListDbcols(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnItemchangedListAttribs(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkListAttribs(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownListAttribs(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnAutomap();
	afx_msg void OnBnClickedBtnMapdelall();
};
