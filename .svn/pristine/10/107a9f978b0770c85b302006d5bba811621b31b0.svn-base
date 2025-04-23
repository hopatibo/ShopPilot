#ifndef AFX_FRAMEDLG_H__2E838DE2_E5E5_11D1_AF40_444553540000__INCLUDED_
#define AFX_FRAMEDLG_H__2E838DE2_E5E5_11D1_AF40_444553540000__INCLUDED_

// FrameDlg.h : Header-Datei
//
class CFrame;
/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CFrameDlg 

class CFrameDlg : public CDialog
{
// Konstruktion
public:
	CString m_VorlagenVerz;
	CFrame* frame;
	CFrameDlg(CFrame* f, int myID = IDD, CWnd* pParent = NULL);   // Standardkonstruktor
	int myIDD;
// Dialogfelddaten
	//{{AFX_DATA(CFrameDlg)
	enum { IDD = IDD_FRAME_CART };
	int		m_b_breite;
	int		m_b_hoehe;
	int		m_f_hoehe;
	BOOL	m_scroll;
	CString	m_template;
	BOOL	m_border;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CFrameDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CFrameDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnVorlAusw();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_FRAMEDLG_H__2E838DE2_E5E5_11D1_AF40_444553540000__INCLUDED_
