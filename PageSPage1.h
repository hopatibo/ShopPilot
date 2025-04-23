// PageSPage1.h : Header-Datei
//

#ifndef __PAGESPAGE1_H__
#define __PAGESPAGE1_H__

/////////////////////////////////////////////////////////////////////////////
// CPageP Dialogfeld
class CShop;

class CPageP : public CPropertyPage
{
	DECLARE_DYNCREATE(CPageP)

// Konstruktion
public:
	CPageP(CShop *sp = NULL, int IDCaption = 0);
	~CPageP();
	CShop *pshop;

	int m_nMakroIndex;

// Dialogfelddaten
	//{{AFX_DATA(CPageP)
	enum { IDD = IDD_LINKMAKRO };
	CString	m_mbutton;
	CString	m_mimage;
	CString	m_mindvtext;
	int		m_lstandard;
	BOOL	m_miticon;
	CString	m_ident;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CPageP)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	void OnStyleClicked(UINT nCmdID);
	//{{AFX_MSG(CPageP)
	afx_msg void OnImgauswahl();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


#endif
