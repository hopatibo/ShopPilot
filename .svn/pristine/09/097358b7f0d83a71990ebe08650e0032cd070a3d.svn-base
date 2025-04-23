#pragma once

#define MYWM_UTILVOUCHER_VOUCHERGENERATED		WM_USER + 0x0001

/*
	Klasse zur Erzeugung und Validierung von Gutscheinbereichen
	Die erzeugten Gutschein sind folgendermassen aufgebaut:
	
		<prefix><numprefix>-<zufallszahl>

	Wobei <zufallszahl> in generateVouchers(...) erzeugt wird und <WORDLENGTH> zeichen lang ist (per default 12).
	Für gültige Gutscheine gilt

		Quersumme("<numprefix>-<zufallszahl>") == 65 * ( <WORDLENGTH> + length(<numprefix>))
*/

class CUtilVoucher
{
public:
	CUtilVoucher(CString prefix, CString numprefix, CWnd* pParentWnd = NULL);
	~CUtilVoucher(void);

	int generateVouchers(int nAmount, CStringArray& out);
	BOOL isValid(CString str);


protected:
	CWnd* m_pParentWnd;
	CString m_strPrefix;
	CString m_strNumPrefix;
	int m_nValidChecksum;

	const static int WORDLENGTH = 12;
	const static int ALPHALENGTH = 36;

	char m_alpha[WORDLENGTH][ALPHALENGTH];

	void buildAlpha();
};
