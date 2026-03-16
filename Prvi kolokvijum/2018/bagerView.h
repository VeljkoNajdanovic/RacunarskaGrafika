
// bagerView.h : interface of the CbagerView class
//

#pragma once
#include "DImage.h"

class CbagerView : public CView
{
protected: // create from serialization only
	CbagerView() noexcept;
	DECLARE_DYNCREATE(CbagerView)

// Attributes
public:
	CbagerDoc* GetDocument() const;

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
	virtual ~CbagerView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

	HENHMETAFILE viljuska;
	CRect viljuskaRect;
	DImage* bager;
	DImage* ruka1;
	DImage* ruka2;
	DImage* pozadina;
	float ruka1Rot, ruka2Rot, viljuskaRot, levoDesno, step;
	void Translate(CDC* pDC, float dX, float dY, bool rightMultiply);
	void Rotate(CDC* pDC, float angle, bool rightMultiply);
	void Scale(CDC* pDC, float sX, float sY, bool rightMultiply);
	void DrawBackground(CDC* pDC);
	void DrawImgTransparent(CDC* pDC, DImage* pImage);
	void DrawBody(CDC* pDC);
	void DrawArm1(CDC* pDC);
	void DrawArm2(CDC* pDC);
	void DrawExcavator(CDC* pDC);
	void DrawFork(CDC* pDC);
// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
};

#ifndef _DEBUG  // debug version in bagerView.cpp
inline CbagerDoc* CbagerView::GetDocument() const
   { return reinterpret_cast<CbagerDoc*>(m_pDocument); }
#endif

