#pragma once


// CSeiteFormularCaptcha-Dialogfeld

class CSeiteFormularCaptcha : public CPropertyPage
{
	DECLARE_DYNAMIC(CSeiteFormularCaptcha)

public:
	CSeiteFormularCaptcha();
	virtual ~CSeiteFormularCaptcha();

	BOOL m_bUseCaptcha;

// Dialogfelddaten
	enum { IDD = IDD_SEITE_FORMULAR_CAPTCHA };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
};
