#pragma once

#include "resource.h"
#include "PropertyPageExt.h"
#include "vpelistctrl.h"

class CHaendlerProp;
class CHaendlerData;

// CHaendlerBenutzerdefPg-Dialogfeld

class CHaendlerBenutzerdefPg : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CHaendlerBenutzerdefPg)

public:
	CHaendlerBenutzerdefPg();
	virtual ~CHaendlerBenutzerdefPg();

	void BuildBufferFromCtrl();
	void SetInitialBuffer();
	void SaveData();
	void ResizeCtrls(int width,int height);
	void EnableDialog(BOOL show);
	BOOL IsModified();

	CNVBuffer* m_pBuffer;
	BOOL m_bLoaded;
	CString m_VorlagenVerz;

	CHaendlerData *haendler;
	CHaendlerProp *m_ps;

// Dialogfelddaten
	enum { IDD = IDD_ARTIKELBENUTZDEF };
	CVpeListCtrl	m_list1;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	virtual BOOL OnSetActive();
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
};
