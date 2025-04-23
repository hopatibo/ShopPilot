/*#ifndef _CITEMPAGE1_GB_
#define _CITEMPAGE1_GB_
#include "resource.h"
#include "PropertyPageExt.h"
#include "afxdisp.h"
#include "atltime.h"

class CIstoolDoc;
class CItemSheet;

class CItemGBPage1 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemGBPage1)

// Konstruktion
public:
	void ResizeCtrls(int width,int height);

	void Show_and_Hide();

	CItemGBPage1();
	~CItemGBPage1();

	CString m_VorlagenVerz;
	CIstoolDoc *m_pdoc;
	CItemSheet *m_ps;

	void EnableDialog(BOOL show);
// Dialogfelddaten
	//{{AFX_DATA(CItemGBPage1)
	enum { IDD = IDD_ARTIKELGB };
	CString	m_idnr;
	CString	m_price;
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemGBPage1)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemGBPage1)
	virtual BOOL OnInitDialog();
	afx_msg void OnChange();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	BOOL m_is_percent;
	COleCurrency m_min_order_value;
	//BOOL m_is_limited;
	int m_gs_count;
	BOOL m_is_interval;
	CTime m_startguelt;
	CTime m_endguelt;
	BOOL m_combineable;
	BOOL m_bGenerated;
	afx_msg void OnBnClickedBtnGenerate();
};
#endif
*/