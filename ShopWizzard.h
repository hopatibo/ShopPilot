// ShopWizzard.h: Schnittstelle für die Klasse ShopWizzard.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SHOPWIZZARD_H__23FC8CFD_E280_11D1_AF40_444553540000__INCLUDED_)
#define AFX_SHOPWIZZARD_H__23FC8CFD_E280_11D1_AF40_444553540000__INCLUDED_

#include "Shop.h"
#include "StyleTempl.h"

class CIstoolDoc;
class CNewShop;

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class ShopWizzard   
{
public:
	BOOL NewShop();
	void OnWizard();
	CNewShop *ps;
	ShopWizzard(CIstoolDoc *doc);
	virtual ~ShopWizzard();
	CIstoolDoc *pd;

};

#endif // !defined(AFX_SHOPWIZZARD_H__23FC8CFD_E280_11D1_AF40_444553540000__INCLUDED_)
