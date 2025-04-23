#pragma once

class CIstoolDoc;
class CAListEditPage_adv;
class CAListEditPage_simple;

#include "mylists.h"

// CAListEditSheet

class CAListEditSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CAListEditSheet)

public:
	CAListEditSheet(CIstoolDoc *pDoc, LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	virtual ~CAListEditSheet();

	BOOL CheckItemsOnListDeletion(CString strListToDelete);
	CAListList				m_listWork;
	CPropertyPage			*m_pLastActivePage;

protected:
	CAListEditPage_adv		*m_pPage_adv;
	CAListEditPage_simple	*m_pPage_simple;
	CIstoolDoc				*m_pDoc;
	
protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual INT_PTR DoModal();
};


