import unittest

from phasec.validation.instrumentation import validate_instrumentation_api


class AccessorValidationTests(unittest.TestCase):
    source='''#include "drace_c.h"
class Data { int m_values[8]; public:
int &value(int i){return m_values[i];}
};
void f(Data &data){drace_read(&data.value(1),drace_tid(),0,3);}
'''

    def test_proven_primitive_reference_accessor_is_valid(self):
        self.assertTrue(validate_instrumentation_api(self.source).passed)

    def test_side_effecting_arguments_and_bodies_stay_rejected(self):
        for bad in (self.source.replace('data.value(1)','data.value(i++)'),
                    self.source.replace('return m_values[i];','++counter;return m_values[i];'),
                    self.source.replace('int &value','int value')):
            self.assertFalse(validate_instrumentation_api(bad).passed)

    def test_unknown_receiver_or_overloaded_container_stays_rejected(self):
        for bad in (self.source.replace('Data &data','External &data'),
                    self.source.replace('int m_values[8]','Mystery m_values'),
                    self.source+'\nvoid g(External &data);\n'):
            self.assertFalse(validate_instrumentation_api(bad).passed)

    def test_pure_value_accessor_can_index_a_reference_but_cannot_be_addressed(self):
        original='''class Data { int m_values[8]; int m_indices[8]; public:
int &value(int i){return m_values[i];}
int index(int i){return m_indices[i];}
};
void f(Data &data){data.value(data.index(1))=0;}
'''
        candidate='#include "drace_c.h"\n'+original+'\nvoid log(Data &data){drace_write(&data.value(data.index(1)),drace_tid(),0,5);}\n'
        self.assertTrue(validate_instrumentation_api(candidate,original).passed)
        self.assertFalse(validate_instrumentation_api(candidate.replace('data.value(data.index(1))','data.index(1)'),original).passed)
        coarse=candidate.replace('&data.value(data.index(1))','&data')
        report=validate_instrumentation_api(coarse,original)
        self.assertFalse(report.passed)
        self.assertIn("whole C++ object"," ".join(report.errors))


if __name__ == "__main__":
    unittest.main()
