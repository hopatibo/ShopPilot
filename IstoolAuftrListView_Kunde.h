#pragma once
#include "istoolauftrlistview.h"
#include "afxcmn.h"

class CIstoolAuftrListView_Kunde :
	public CIstoolAuftrListView
{
	DECLARE_DYNCREATE(CIstoolAuftrListView_Kunde)
public:
	CIstoolAuftrListView_Kunde(void);
	~CIstoolAuftrListView_Kunde(void);
	DECLARE_MESSAGE_MAP()
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSelchangeAuftrag(NMHDR* pNMHDR, LRESULT* pResult);
};
