// DoImport.h: Schnittstelle für die Klasse CDoImport.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DOIMPORT_H__BDE8D981_CEFC_11D2_BE5F_CB3B397CDB58__INCLUDED_)
#define AFX_DOIMPORT_H__BDE8D981_CEFC_11D2_BE5F_CB3B397CDB58__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class CIstoolDoc;
class CItem;
class CPage;
class CCatAttribData;

#define  IMP_ITEMS	1
#define	 IMP_LISTS	2
#define	 IMP_PAGES	4
#define	 IMP_SCAT	8
#define	 IMP_USER	16
#define	 IMP_ORDR	32
#define	 IMP_OPOS	64
#define	 IMP_SITEMS	128
#define  IMP_SCATPG 256
#define	 IMP_MERCH	512
#define	 IMP_ADR   1024
#define	 IMP_KIP   2048


class CDoImport  
{
public:
	typedef enum
	{
	IMPORT_DEL,			// Vor Import alles löschen
	IMPORT_UPDATE,		// Aktualisieren
	IMPORT_ADJUST       // abgleichen
	} IMPORT_TYPE;

	BOOL m_nverknpfloeschen;
	BOOL m_verknpfauto;
	BOOL m_orderbyimport;
	BOOL m_addroot;
	BOOL m_rootflag;

	CString m_rootline;

	void DeleteCatalog(int d);
	void DeleteUserCatalog();
	void DeleteAddressCatalog();
	void DeleteKipCatalog();
	void DeleteOrders();
	void DeleteMerchs();
	void HideSCat(CString filename,CString trenner);
	void CloneSCat();
	void HideSCatPages(CString filename,CString trenner);
	void CloneSCatPages();
	void setAutoGenImageFlag(CItem* pItem, CString strField, CString strNewImage, CCatAttribData* ad = NULL);
	int Import(CString filename,CString trenner,IMPORT_TYPE update=IMPORT_DEL,
		BOOL  loeschen = FALSE, int select_deletable_parts = 0);
	int TestFile(CString filename,CString trenner,IMPORT_TYPE update=IMPORT_DEL);
	CDoImport(CIstoolDoc *doc);
	virtual ~CDoImport();
	CPage* CreateNotAssignedPage(CString Id,CString Pgref);
	CItem* CreateNotAssignedItem(CString Id);
	CIstoolDoc *mydoc;
	CPage *nicht_zugeordnet;
	BOOL SaveItem(BOOL update, CString buf, int pos, CItem *it, BOOL  loeschen, CString trenner, BOOL bNoAutoGenImages = TRUE);
	CString generate_password();
 
};

#endif // !defined(AFX_DOIMPORT_H__BDE8D981_CEFC_11D2_BE5F_CB3B397CDB58__INCLUDED_)
