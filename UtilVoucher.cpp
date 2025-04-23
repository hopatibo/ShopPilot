#include "StdAfx.h"
#include ".\utilvoucher.h"

CUtilVoucher::CUtilVoucher(CString prefix, CString numprefix, CWnd* pParentWnd)
{
	m_pParentWnd = pParentWnd;
	m_nValidChecksum = 65 * ( WORDLENGTH + numprefix.GetLength());
	m_strPrefix = prefix;
	m_strNumPrefix = numprefix + "-";
	buildAlpha();
}

CUtilVoucher::~CUtilVoucher(void)
{
}

int CUtilVoucher::generateVouchers(int nAmount, CStringArray& out) {
	out.RemoveAll();
	int runs = 0;
	int iGen = 0;

	if (nAmount <= 0) { return 0; }

	CString str = "";
	CMapStringToOb map(nAmount + nAmount/4);
	CObject *dummy = NULL;

	srand( (unsigned)time( NULL ) );
	
	while (iGen < nAmount) {
		runs++;
		str = m_strNumPrefix;

		for (int i = 0; i < WORDLENGTH; i++) {
			int y = rand() % ALPHALENGTH;
			int x = rand() % WORDLENGTH;
			str += m_alpha[x][y];
        }

		if (isValid(str)) {
			if (!map.Lookup(str, dummy)) {
				map.SetAt(str, NULL);
                out.Add(m_strPrefix + str);
				if (m_pParentWnd) {
					m_pParentWnd->PostMessage(MYWM_UTILVOUCHER_VOUCHERGENERATED, iGen);
				}
				iGen++;
            } else {
            }
        }
	}

	return runs;
}

void CUtilVoucher::buildAlpha() {
	for (int i = 0; i < WORDLENGTH; i++) {
		for (int j = 0; j < 26; j++) {
			m_alpha[i][j] = j+65;
		}
		for (int j = 26; j < 36; j++) {
			m_alpha[i][j] = j+22;
		}
	}
}

BOOL CUtilVoucher::isValid(CString str) {
	int sum = 0;
	for (int i = 0; i < str.GetLength(); i++) {
        sum += str[i];//int(ord(substr($id, $i, 1)));
    }
    
    //#print "$cs | $sum";
    
    if (sum == m_nValidChecksum) { return TRUE; }
    
    return FALSE;
}