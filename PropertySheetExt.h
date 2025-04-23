#pragma once

#define PSEXT_BTNHEIGHT 20

class CPropertyPageExt;

// CPropertySheetExt

class CPropertySheetExt : public CPropertySheet
{
	DECLARE_DYNAMIC(CPropertySheetExt)

public:
	CPropertySheetExt(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CPropertySheetExt(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	virtual ~CPropertySheetExt();
	void Resize(CPropertyPageExt* sender = NULL, int iBorderLeft = 0,
						int iBorderTop = 30, int iBorderRight = 0, int iBorderBottom = PSEXT_BTNHEIGHT);
	virtual CPropertyPageExt* GetPage(int nPage);
protected:
	DECLARE_MESSAGE_MAP()
public:
	BOOL IsModified(void);
	void SetAllModified(BOOL bModified);
	CPropertyPageExt* GetActivePage();
private:
	// Test, ob Parentview die ViewTabs mitzeichnen muss
	BOOL HasTabs(CRuntimeClass* pClass);
public:
	virtual BOOL OnInitDialog();
};


