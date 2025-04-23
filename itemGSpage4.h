#ifndef _CITEMPAGE4_GS_
#define _CITEMPAGE4_GS_
#include "resource.h"
#include "PropertyPageExt.h"

class CSubItem;
class CIstoolDoc;
class CItemSheet;


/////////////////////////////////////////////////////////////////////////////
// wegen nicht modalem Property Sheet

class CItemGSPage4 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemGSPage4)

// Konstruktion
public:
	void ResizeCtrls(int width,int height);
public:
	BOOL Save();
	CItemGSPage4();
	~CItemGSPage4();

	//CItem *item;
	CIstoolDoc *m_pdoc;
	CItemSheet* m_ps;
	CString m_VorlagenVerz;

	void EnableDialog(BOOL show);

// Dialogfelddaten
	//{{AFX_DATA(CItemGSPage4)
	enum { IDD = IDD_ARTIKELGS2 };
	CString	m_description;
	CString	m_picture;
	CString	m_ergaenz1;
	CString	m_ergaenz2;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemGSPage4)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemGSPage4)
	afx_msg void OnBildAusw();
	afx_msg void OnEditbild();
	virtual BOOL OnInitDialog();
	afx_msg void OnChange();
	afx_msg void OnSetfocusDescription();
	afx_msg void OnSetfocusDescription2();
	afx_msg void OnSetfocusDescription3();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
#endif
