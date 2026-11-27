#ifndef __NT_CV_TEST_H_
#define __NT_CV_TEST_H_


enum CV_RET_CODE {
    CV_PASS,
    CV_FAIL,
    CV_TO_BE_CONFIRMED = 0xfffe,
    CV_UNKOWN = 0xffff,
};

typedef enum {
    CV_NT_CASE_STA_NOT_START = 0,
    CV_NT_CASE_STA_WAIT,
    CV_NT_CASE_STA_END,
} cv_nt_case_sta_e;

typedef int (*nt_cv_test_case_handler)(void *);

typedef struct nt_cv_report {
        uint32_t run_times : 16;
        uint32_t success_times : 16;
        int ret;
} nt_cv_report_t;

typedef struct nt_cv_test_case {
        int case_id;                            /* case id */
        nt_cv_test_case_handler test_handler;   /* test case handler */
} nt_cv_test_case_t;

#endif  /* __NT_CV_TEST_H_ */