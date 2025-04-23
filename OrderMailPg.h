#ifndef AFX_OrderMailPG_H__2884BB43_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_OrderMailPG_H__2884BB43_65E1_11D2_AF41_442B08C10000__INCLUDED_

// OrderMailPg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderMailPg 
class CFrame;
class CShop;

class COrderMailPg : public CPropertyPage
{
	DECLARE_DYNCREATE(COrderMailPg)

// Konstruktion
public:
	COrderMailPg(CFrame *myf = NULL,CShop *mys = NULL);
	~COrderMailPg();
	CFrame* frame;
	CShop* shop;

// Dialogfelddaten
	//{{AFX_DATA(COrderMailPg)
	enum { IDD = IDD_ORDER_MAIL };
	int		m_w_hoehe;
	int		m_w_breite;
	BOOL	m_neu_fenster;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderMailPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COrderMailPg)
	virtual BOOL OnInitDialog();
	afx_msg void OnCheckNeuFenster();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	int m_startkdnr;
	int m_startbstnr;
	BOOL m_kundeauto;
	BOOL m_haendlerwechseln;
	BOOL m_wk_loeschen;
};
#endif
