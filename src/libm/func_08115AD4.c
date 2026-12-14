/* newlib powf wrapper (w_powf.c). The original libm was built without -mthumb-interwork
 * (it returns with pop {r4-r7, pc}), so its config/functions.json entry sets its own flags. */
struct exception {
    int type;
    char *name;
    double arg1;
    double arg2;
    double retval;
    int err;
};

#define _LIB_VERSION (*(int *)0x08D2B9BC)
#define POWF_NAME ((char *)0x08D2B920)
#define HUGE_VAL (*(double *)0x08D2B9B4)
#define HUGE 3.40282347e+38F

float func_08115EC0(float, float);
int func_08116908(float);
int func_081168F0(float);
int func_08116770(struct exception *);
int *func_0811849C(void);
double func_08116784(double);

float func_08115AD4(float x, float y)
{
    float z;
    struct exception exc;
    int lv;
    z = func_08115EC0(x, y);
    lv = _LIB_VERSION;
    if (lv == -1 || func_08116908(y)) return z;
    if (func_08116908(x)) {
        if (y == (float)0.0) {
            exc.type = 1;
            exc.name = POWF_NAME;
            exc.err = 0;
            exc.arg1 = (double)x;
            exc.arg2 = (double)y;
            exc.retval = x;
            if (lv == -1 || lv == 2) exc.retval = 1.0;
            else if (!func_08116770(&exc)) {
                *func_0811849C() = 33;
            }
            if (exc.err != 0)
                *func_0811849C() = exc.err;
            return (float)exc.retval;
        } else
            return z;
    }
    if (x == (float)0.0) {
        if (y == (float)0.0) {
            exc.type = 1;
            exc.name = POWF_NAME;
            exc.err = 0;
            exc.arg1 = (double)x;
            exc.arg2 = (double)y;
            exc.retval = 0.0;
            if (lv != 0) exc.retval = 1.0;
            else if (!func_08116770(&exc)) {
                *func_0811849C() = 33;
            }
            if (exc.err != 0)
                *func_0811849C() = exc.err;
            return (float)exc.retval;
        }
        if (func_081168F0(y) && y < (float)0.0) {
            exc.type = 1;
            exc.name = POWF_NAME;
            exc.err = 0;
            exc.arg1 = (double)x;
            exc.arg2 = (double)y;
            if (lv == 0)
                exc.retval = 0.0;
            else
                exc.retval = -HUGE_VAL;
            if (_LIB_VERSION == 2)
                *func_0811849C() = 33;
            else if (!func_08116770(&exc)) {
                *func_0811849C() = 33;
            }
            if (exc.err != 0)
                *func_0811849C() = exc.err;
            return (float)exc.retval;
        }
        return z;
    }
    if (!func_081168F0(z)) {
        if (func_081168F0(x) && func_081168F0(y)) {
            if (func_08116908(z)) {
                exc.type = 1;
                exc.name = POWF_NAME;
                exc.err = 0;
                exc.arg1 = (double)x;
                exc.arg2 = (double)y;
                if (lv == 0)
                    exc.retval = 0.0;
                else
                    exc.retval = 0.0 / 0.0;
                if (_LIB_VERSION == 2)
                    *func_0811849C() = 33;
                else if (!func_08116770(&exc)) {
                    *func_0811849C() = 33;
                }
                if (exc.err != 0)
                    *func_0811849C() = exc.err;
                return (float)exc.retval;
            } else {
                exc.type = 3;
                exc.name = POWF_NAME;
                exc.err = 0;
                exc.arg1 = (double)x;
                exc.arg2 = (double)y;
                if (lv == 0) {
                    exc.retval = HUGE;
                    y *= 0.5;
                    if (x < 0.0 && func_08116784(y) != y) exc.retval = -HUGE;
                } else {
                    double hv = HUGE_VAL;
                    exc.retval = hv;
                    y *= 0.5;
                    if (x < 0.0 && func_08116784(y) != y) exc.retval = -hv;
                }
                if (_LIB_VERSION == 2)
                    *func_0811849C() = 34;
                else if (!func_08116770(&exc)) {
                    *func_0811849C() = 34;
                }
                if (exc.err != 0)
                    *func_0811849C() = exc.err;
                return (float)exc.retval;
            }
        }
    }
    if (z == (float)0.0 && func_081168F0(x) && func_081168F0(y)) {
        exc.type = 4;
        exc.name = POWF_NAME;
        exc.err = 0;
        exc.arg1 = (double)x;
        exc.arg2 = (double)y;
        exc.retval = 0.0;
        if (_LIB_VERSION == 2)
            *func_0811849C() = 34;
        else if (!func_08116770(&exc)) {
            *func_0811849C() = 34;
        }
        if (exc.err != 0)
            *func_0811849C() = exc.err;
        return (float)exc.retval;
    }
    return z;
}
