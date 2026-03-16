
// lampaView.h : interface of the ClampaView class
//

#pragma once
#include "DImage.h"

class ClampaView : public CView
{
protected: // create from serialization only
	ClampaView() noexcept;
	DECLARE_DYNCREATE(ClampaView)

// Attributes
public:
	ClampaDoc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~ClampaView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	DImage* baza;
	DImage* ruka1;
	DImage* ruka2;
	DImage* glava;
	DImage* pozadina;
	DImage* bazaSenka;
	DImage* ruka1Senka;
	DImage* ruka2Senka;
	DImage* glavaSenka;

	float ruka1Rot;
	float ruka2Rot;
	float glavaRot;
	float step;

	void Translate(CDC* pDC, float dX, float dY, bool rightMultiply);
	void Rotate(CDC* pDC, float angle, bool rightMultiply);
	void Scale(CDC* pDC, float sX, float sY, bool rightMultiply);
	void DrawBackground(CDC* pDC);
	void DrawImgTransparent(CDC* pDC, DImage* pImage);
	void DrawLampBase(CDC* pDC, bool bIsShadow);
	void DrawLampArm1(CDC* pDC, bool bIsShadow);
	void DrawLampArm2(CDC* pDC, bool bIsShadow);
	void DrawLampHead(CDC* pDC, bool bIsShadow);
	void DrawLamp(CDC* pDC, bool bIsShadow);
	void DrawLampShadow(CDC* pDC);
// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
};

#ifndef _DEBUG  // debug version in lampaView.cpp
inline ClampaDoc* ClampaView::GetDocument() const
   { return reinterpret_cast<ClampaDoc*>(m_pDocument); }
#endif

