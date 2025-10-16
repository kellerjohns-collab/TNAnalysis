from TNAnalysis.enums import Trigger

from ttHcc.SensitivityStudy import JobConfig0LBase


class JobConfig(JobConfig0LBase):
    triggerType = Trigger.Multijet
