// Output is validated against both the current launch and the native boot cells.
struct Layout {
    char profile=0;
    int w=0,h=0;
    bool native() const {
        return (profile=='S'||profile=='X') &&
            ((w==1920&&h==1200)||(w==2560&&h==1600));
    }
    int stage() const {return 3840*h/w;}
    int ringOffset() const {return (stage()-2160)/2;}
    int poolSlot() const {return profile=='S'?4:5;}
    static int tiles(int n){return (n+127)/128;}
    LONG64 bytes(int height) const {
        const LONG64 count=tiles(3840)*tiles(height)+tiles(w)*tiles(h);
        const LONG64 quantum=2LL<<20;
        return (count*2*65536+quantum-1)/quantum*quantum;
    }
};
static Layout layout;
