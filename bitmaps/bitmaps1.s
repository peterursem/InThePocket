;	Peter Ursem
;	purse327@mtroyal.ca

;	Logan Campbell
;	lcamp702@mtroyal.ca

;	COMP2659-001
;	Steve Kalmar

;	In the Pocket - Checkpoint 3
;	Due: Nov 13, 2026
;	raster/bitmap1.s    

;	Status:
;	  Not Tested:
;
;	  Visual Tests:
;		bg_alt

;	Purpose:
;	Define bitmaps from binary files

; ===============  BACKGROUNDS  ===============
; 640px wide bitmaps to plot in their entirety.
; UINT32 bg1[BG_HEIGHT]
		xdef		_bg_alt
_bg_alt:		
		incbin		"bg\bg_alt.bin"
