"""Independent arithmetic check for the view formulas, Python 3."""
for w,h in [(1120,780),(1280,720),(1920,1080),(1024,768),(1440,900),(2560,1440)]:
    s=min(w/1120,h/780)
    ox,oy=round((w-s*1120)/2),round((h-s*780)/2)
    def reverse(x,y):
        u,v=(x-ox)/s,(y-oy)/s
        if 24<=u<784 and 224<=v<680:
            return (u-24)/.76,(v-224)/.76
    errors=[]
    for x in range(50,1000,50):
        for y in range(50,600,50):
            px,py=round(ox+s*(24+.76*x)),round(oy+s*(224+.76*y))
            a,b=reverse(px,py)
            errors.extend([abs(a-x),abs(b-y)])
            if (x,y)==(250,300): marker=(px,py,a,b)
    assert max(errors)<=.5/(.76*s)+1e-9
    assert reverse(0,0) is None
    print(w,h,ox,oy,len(errors)//2,round(max(errors),5),marker)
