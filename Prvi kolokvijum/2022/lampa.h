
// lampa.h : main header file for the lampa application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// ClampaApp:
// See lampa.cpp for the implementation of this class
//

class ClampaApp : public CWinApp
{
public:
	ClampaApp() noexcept;


// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern ClampaApp theApp;
