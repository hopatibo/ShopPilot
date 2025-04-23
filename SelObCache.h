#pragma once
#include "afx.h"

class CPage;
class CItem;
class CSubItem;
class CIstoolDoc;
class CSelObCache :
	public CObject
	{
	public:
		CSelObCache(CIstoolDoc* pdoc);
		~CSelObCache(void);

		CPage* m_pPage;
		CItem* m_pItem;
		CItem* m_pSubItem;
		int m_iSelTab;

		int m_iSelIstoolView;
		int m_iSelIstoolSubView;

		CIstoolDoc* m_pDoc;
		//BOOL m_bRightView
		int RestoreMView(void);
		void SaveSheets(void);
	};
