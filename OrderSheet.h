#pragma once

#include "PropertySheetExt.h"
#include "orderpagestatus.h"
#include "orderpagebd.h"
class COrderItem;//

// COrderSheet

class COrderSheet : public CPropertySheetExt
{
	DECLARE_DYNAMIC(COrderSheet)

public:
	COrderSheet(COrderItem *order,CIstoolDoc *d, CWnd* pWndParent = NULL);
	//COrderSheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	//COrderSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	virtual ~COrderSheet();
	void EnableAllCtrls(BOOL bEnable = TRUE);
	public:
	CIstoolDoc *m_pDoc;
	COrderItem* m_pOrder;
	void SetTitle(CString tit);
	BOOL saveData();
	void setData(BOOL update = FALSE);

	void SetAllModified(BOOL bModified = true);
	BOOL IsModified();

	//void SaveSheet();
	void SetOrder(COrderItem* pOrder);

	COrderPageStatus	m_PageStatus;
	COrderPageBD		m_PageBD;

	//{{AFX_VIRTUAL(COrderItemSheet)
	public:
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

private:
	
	
protected:
	DECLARE_MESSAGE_MAP()
};


