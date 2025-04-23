#ifndef AFX_HaendlerProp_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_HaendlerProp_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_

// HaendlerProp.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// CHaendlerProp

#include "PropertySheetExt.h"

#include "HaendlerVersandPg.h"
#include "HaendlerRabattPg.h"
#include "HaendlerMinderPg.h"
#include "HaendlerZahlartAusw1.h"
#include "HaendlerEigenPg1.h"
#include "HaendlerSonstPg.h"
#include "HaendlerImpressumPg.h"
#include "HaendlerBenutzerdefPg.h"

class CFrame;
class CShop;
class CHaendlerData;
class CIstoolDoc;

class CHaendlerProp : public CPropertySheetExt
{
	DECLARE_DYNAMIC(CHaendlerProp)

// Konstruktion
public:
	CHaendlerProp(CHaendlerData *h,CIstoolDoc *d, CWnd* pWndParent = NULL);

// Attribute
public:
	virtual ~CHaendlerProp();
	void EnableAllCtrls(BOOL bEnable = TRUE);
	CIstoolDoc *m_pDoc;
	CHaendlerData *m_pHaendler;
	void SetTitle(CString tit);
	BOOL saveData();
	void setData(BOOL update = FALSE);

	CString m_VorlagenVerz;

	void SetAllModified(BOOL bModified = true);
	BOOL IsModified();

	//void SaveSheet();
	void SetHaendler(CHaendlerData* pHaendler);

	CHaendlerEigenPg1		m_page1;
	CHaendlerVersandPg		m_page3;
	CHaendlerRabattPg		m_page5;
	CHaendlerMinderPg		m_page6;
	CHaendlerZahlartAusw	m_page7;
	CHaendlerSonstPg		m_page8;
	CHaendlerImpressumPg	m_page9;
	CHaendlerBenutzerdefPg	m_page10;

	//{{AFX_VIRTUAL(COrderItemSheet)
	public:
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

private:
	
	
protected:
	DECLARE_MESSAGE_MAP()
};
#endif
