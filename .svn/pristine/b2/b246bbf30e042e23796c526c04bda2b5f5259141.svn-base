#ifndef _CITEMPAGE1_GS_
#define _CITEMPAGE1_GS_
#include "resource.h"
#include "PropertyPageExt.h"
#include "afxdisp.h"
#include "atltime.h"
#include "afxwin.h"

class CIstoolDoc;
class CItemSheet;

class CItemGSPage1 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemGSPage1)

// Konstruktion
public:
	void ResizeCtrls(int width,int height);

	void BuilSteuersatzCombo(); 
	int selectedSteuersatz;

	void Show_and_Hide();

	CItemGSPage1();
	~CItemGSPage1();

	CString m_VorlagenVerz;
	CIstoolDoc *m_pdoc;
	CItemSheet *m_ps;

	void EnableDialog(BOOL show);
// Dialogfelddaten
	//{{AFX_DATA(CItemGSPageOld1)
	enum { IDD = IDD_ARTIKELGS };
	CString	m_idnr;
	CString	m_price;
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemGSPage1)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemGSPage1)
	virtual BOOL OnInitDialog();
	afx_msg void OnChange();
	afx_msg void OnCbnSelendokSteuersatz();

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	BOOL m_is_percent;
	COleCurrency m_min_order_value;
	BOOL m_is_limited;
	int m_gs_count;
	BOOL m_is_interval;
	CTime m_startguelt;
	CTime m_endguelt;
	BOOL m_is_autocart;
	BOOL m_productvisiable;
	BOOL m_combineable;
	CComboBox m_steuersatz;
};
#endif
