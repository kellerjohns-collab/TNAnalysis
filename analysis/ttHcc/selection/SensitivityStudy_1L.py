from TNAnalysis.enums import Trigger

from ttHcc.SensitivityStudy import JobConfig1LBase


class JobConfig(JobConfig1LBase):
    triggerType = Trigger.SingleLepton
