#ifndef _CITEMPAGE6_GS_
#define _CITEMPAGE6_GS_
#include "resource.h"
#include "PropertyPageExt.h"


#include "vpelistctrl.h"
class CItemSheet;
class CIstoolDoc;
class CItem;


class CItemGSPage6 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemGSPage6)

// Konstruktion
public:
	CItemGSPage6();
	~CItemGSPage6();

	void BuildBufferFromCtrl();
	void SetInitialBuffer();
	void SaveData();
	void ResizeCtrls(int width,int height);
	void EnableDialog(BOOL show);
	BOOL IsModified();

	CItem *item;
	CItemSheet *m_ps;

	CNVBuffer* m_pBuffer;

	CString m_VorlagenVerz;

	BOOL m_bLoaded;

// Dialogfelddaten
	//{{AFX_DATA(CItemGSPage6)
	enum { IDD = IDD_ARTIKELBENUTZDEF };
	CVpeListCtrl	m_list1;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemGSPage6)
	public:
	virtual BOOL OnKillActive();
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemGSPage6)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
#endif
