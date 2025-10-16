from TNAnalysis.enums import Trigger

from ttHcc.SensitivityStudy import JobConfig2LBase


class JobConfig(JobConfig2LBase):
    triggerType = Trigger.SingleLepton
