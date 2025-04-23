// PagePreviewWnd.h : Header-Datei
//
// Diese Datei enthält das Vorschaufenster, das vom
// CPageSheet Eigenschaftsblatt verwendet wird.

/////////////////////////////////////////////////////////////////////////////
// CPagePreviewWnd Fenster

#ifndef __PAGEPREVIEWWND_H__
#define __PAGEPREVIEWWND_H__

class CPageP;
class HTMLMakro;

class CPagePreviewWnd : public CWnd
{
// Konstruktion
public:
	CPagePreviewWnd();

// Attribute
public:

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte Überschreibungen virtueller Funktionen
	//{{AFX_VIRTUAL(CPagePreviewWnd)
	//}}AFX_VIRTUAL

// Implementierung
public:
	CPageP* pg;
	HTMLMakro* hm;
	virtual ~CPagePreviewWnd();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CPagePreviewWnd)
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif		// __PAGEPREVIEWWND_H__