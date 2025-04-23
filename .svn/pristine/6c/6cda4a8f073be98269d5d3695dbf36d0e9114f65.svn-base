#pragma once

class CShop;
class CSearchSortPg : public CPropertyPage
{
	DECLARE_DYNAMIC(CSearchSortPg)

public:
	CSearchSortPg(CShop *pShop = NULL);
	virtual ~CSearchSortPg();

// Dialogfelddaten
	enum { IDD = IDD_SEARCHSORT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
protected:
	virtual void OnOK();
public:
	CShop* m_pShop;
	CComboBox m_comboCols;
};
