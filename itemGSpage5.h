#ifndef _CITEMPAGE5_GS_
#define _CITEMPAGE5_GS_
#include "resource.h"
#include "PropertyPageExt.h"


class CItemSheet;
class CIstoolDoc;

class CItemGSPage5 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemGSPage5)

// Konstruktion

public:
	void ResizeCtrls(int width,int height);

	CItemGSPage5();
	~CItemGSPage5();
	CItemSheet* m_ps;
	//CItem *item;
	CIstoolDoc *m_pdoc;
	void EnableDialog(BOOL show);

// Dialogfelddaten
	//{{AFX_DATA(CItemGSPage5)
	enum { IDD = IDD_ARTIKELGS3 };
	CString	m_ergaenz3;
	CString	m_ergaenz4;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemGSPage5)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemGSPage5)
	virtual BOOL OnInitDialog();
	afx_msg void OnChange();
	afx_msg void OnSetfocusDescription4();
 	afx_msg void OnSetfocusDescription5();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
#endif