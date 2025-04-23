#ifndef AFX_OrderUstPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_OrderUstPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_

// OrderUstPg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderUstPg 
class CShop;

class COrderUstPg : public CPropertyPage
{
	DECLARE_DYNCREATE(COrderUstPg)

// Konstruktion
public:
	COrderUstPg(CShop *s = NULL);
	~COrderUstPg();
	CShop *mys;

// Dialogfelddaten
	//{{AFX_DATA(COrderUstPg)
	enum { IDD = IDD_ORDER_UST };
	float	m_ustsatz;
	CString	m_usttext;
	float	m_ustsatz2;
	float	m_ustsatz3;
	float	m_ustsatz4;
	float	m_ustsatz5;
	float	m_ustsatz6;
	CTime   m_neueustdate;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderUstPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COrderUstPg)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_OrderUstPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
