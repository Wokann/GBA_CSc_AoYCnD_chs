#include "obj.h"
#include "package.h"

struct ObjResources {
    const struct Graphic *const *graphics;
    const struct ObjFrame *const *frames;
    const ObjStep *const *const *animations;
};

extern const struct Graphic *const gPackage_06_OBJ00_Graphics[];
extern const struct ObjFrame *const gPackage_07_OBJ00_OAM[];
extern const ObjStep *const *const gPackage_08_OBJ00_Animations[];

extern const struct Graphic *const gPackage_12_OBJ01_Graphics[];
extern const struct ObjFrame *const gPackage_13_OBJ01_OAM[];
extern const ObjStep *const *const gPackage_14_OBJ01_Animations[];

extern const struct Graphic *const gPackage_15_OBJ02_Graphics[];
extern const struct ObjFrame *const gPackage_16_OBJ02_OAM[];
extern const ObjStep *const *const gPackage_17_OBJ02_Animations[];

extern const struct Graphic *const gPackage_18_OBJ03_Graphics[];
extern const struct ObjFrame *const gPackage_19_OBJ03_OAM[];
extern const ObjStep *const *const gPackage_20_OBJ03_Animations[];

extern const struct Graphic *const gPackage_21_OBJ04_Graphics[];
extern const struct ObjFrame *const gPackage_22_OBJ04_OAM[];
extern const ObjStep *const *const gPackage_23_OBJ04_Animations[];

extern const struct Graphic *const gPackage_24_OBJ05_Graphics[];
extern const struct ObjFrame *const gPackage_25_OBJ05_OAM[];
extern const ObjStep *const *const gPackage_26_OBJ05_Animations[];

extern const struct Graphic *const gPackage_09_OBJ06_Graphics[];
extern const struct ObjFrame *const gPackage_10_OBJ06_OAM[];
extern const ObjStep *const *const gPackage_11_OBJ06_Animations[];

const struct ObjResources gObjResources[] = {
    { gPackage_06_OBJ00_Graphics, gPackage_07_OBJ00_OAM, gPackage_08_OBJ00_Animations },
    { gPackage_12_OBJ01_Graphics, gPackage_13_OBJ01_OAM, gPackage_14_OBJ01_Animations },
    { gPackage_15_OBJ02_Graphics, gPackage_16_OBJ02_OAM, gPackage_17_OBJ02_Animations },
    { gPackage_18_OBJ03_Graphics, gPackage_19_OBJ03_OAM, gPackage_20_OBJ03_Animations },
    { gPackage_21_OBJ04_Graphics, gPackage_22_OBJ04_OAM, gPackage_23_OBJ04_Animations },
    { gPackage_24_OBJ05_Graphics, gPackage_25_OBJ05_OAM, gPackage_26_OBJ05_Animations },
    { gPackage_09_OBJ06_Graphics, gPackage_10_OBJ06_OAM, gPackage_11_OBJ06_Animations },
};
