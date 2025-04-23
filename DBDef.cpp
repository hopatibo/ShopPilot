#include "stdafx.h"
#include "DBDef.h"


CDBDef::CDBDef(void)
{
	AfxTrace("CDBDef=%p\n", this);
}


CDBDef::~CDBDef(void)
{
}

BOOL CDBDef::OpenEx(LPCTSTR lpszConnectString, DWORD dwOptions)
{
    ENSURE_VALID(this);
    ENSURE_ARG(lpszConnectString == NULL || AfxIsValidString(lpszConnectString));
    ENSURE_ARG(!(dwOptions & noOdbcDialog && dwOptions & forceOdbcDialog));

    // Exclusive access not supported.
    ASSERT(!(dwOptions & openExclusive));

    m_bUpdatable = !(dwOptions & openReadOnly);

    TRY
    {
    m_strConnect = lpszConnectString;

	if( m_strConnect.GetLength() > 0 ) { // yet another workaround…
		DATA_BLOB connectBlob;
		connectBlob.pbData = (BYTE *)(LPCTSTR)m_strConnect;
		connectBlob.cbData = (DWORD)(AtlStrLen(m_strConnect) + 1) * sizeof(TCHAR);
		if (CryptProtectData(&connectBlob, NULL, NULL, NULL, NULL, 0, &m_blobConnect))
		{
			SecureZeroMemory((BYTE *)(LPCTSTR)m_strConnect, m_strConnect.GetLength() * sizeof(TCHAR));
			m_strConnect.Empty();
		}
	}

    // Allocate the HDBC and make connection
    AllocConnect(dwOptions);
    if(!Connect(dwOptions))
    {
        m_blobConnect.pbData = NULL;
        return FALSE;
    }

    // Verify support for required functionality and cache info
    VerifyConnect();
    GetConnectInfo();
    }
    CATCH_ALL(e)
    {
		// HERE IT IS, the workaround (hopefully temporary) for MFC bug with OpenEx corrupting memory
		// http://connect.microsoft.com/VisualStudio/feedback/details/760371/localfree-called-twice-in-cdatabase-mfc-11
		m_blobConnect.pbData = NULL;
		Free();
		THROW_LAST();
    }
    END_CATCH_ALL

    return TRUE;
}

CString CDBDef::GetConnectEx()  
{  
    CString strConnect = m_strConnect;  
  
    if (strConnect.GetLength() == 0)  
    {  
        DATA_BLOB connectBlob;  
        if (CryptUnprotectData(&m_blobConnect, NULL, NULL, NULL, NULL, 0, &connectBlob))  
        {  
			strConnect = (LPTSTR)connectBlob.pbData;  
			LocalFree(connectBlob.pbData);  
        }  
    }  
  
    return strConnect;  
}