#pragma once

#include "vpelistctrl.h"
#include "catobj.h"
#include "PropertyPageExt.h"

class COrderItem;
class COrderSheet;

// COrderItemPageBD-Dialogfeld

class COrderPageBD : public CPropertyPageExt
{
	DECLARE_DYNAMIC(COrderPageBD)

public:
	COrderPageBD();
	virtual ~COrderPageBD();

	void BuildBufferFromCtrl();
	void SetInitialBuffer();
	void EnableDialog(BOOL show);
	BOOL IsModified();
	void SaveData();
	void ResizeCtrls(int width,int height);

	CNVBuffer* m_pBuffer;
	COrderSheet *m_ps;

	COrderItem *order;
	CIstoolDoc* m_pdoc;

	BOOL m_bLoaded;

// Dialogfelddaten
	enum { IDD = IDD_ORDER_BENUTZERDEF };
	CVpeListCtrl m_list1;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnSetActive();
	virtual BOOL OnKillActive();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
};
