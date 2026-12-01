SeverityNames=(Informational=0x1)
			   
FacilityNames=(Null=0x0:NULLFACILITY_KTMUTIL)

MessageId=0x2710
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2710
Language=English
---- Commands Supported ----

tx     Commands related to transactions
tm     Commands related to transaction managers
.

MessageId=0x2711
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2711
Language=English
Error: %0
.

MessageId=0x2712
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2712
Language=English
Forces a transaction that has an undetermined outcome to either a committed or a rolled-back outcome.

Usage : 
        ktmutil tx force commit {TmGuid} {TxGuid}
        ktmutil tx force rollback {TmGuid} {TxGuid}

		Eg : ktmutil tx force commit {some-guid-here}
		
		*** WARNING: use of this command may cause data corruption and
		*** transactional inconsistency!  
		
		This command is provided because it may be necessary in the event that
		a superior ResourceManager is uninstalled, and will never come back
		online; or in the event that a superior tm logfile is corrupted or
		deleted.  This command will allow a dependent tm logfile to receive an
		outcome, and thus remove this dependency and make forward progress.
		
		However, it should be used only with caution, and an acceptance of the
		possible data corruption issues.
		
.

MessageId=0x2713
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2713
Language=English
Forgets a transaction that is waiting for a response from a subordinate enlistment or tm

Usage : ktmutil tx forget {TmGuid} {RmGuid} {EnGuid}

   Eg : ktmutil tx forget {some-guid-here} {some-guid-here} {some-guid-here}
   
   *** WARNING: use of this command may cause data corruption and
   *** transactional inconsistency!  
   
   This command is provided because it may be necessary in the event that
   a ResourceManager is uninstalled, and will never come back online; or
   in the event that a subordinate tm logfile is corrupted or deleted.
   This command will allow a dependent tm logfile to forget a
   transaction, and thus remove this dependency and make forward
   progress.  
   
   However, it should be used only with caution, and an acceptance of the
   possible data corruption issues.
.

MessageId=0x2714
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2714
Language=English
Usage : 
        ktmutil tx info {TmGuid} {TxGuid}
   Eg : ktmutil tx info {some-Tm-guid-here} {some-Tx-guid-here}
.

MessageId=0x2715
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2715
Language=English
Usage : 
        ktmutil tx list       Lists all transactions
        ktmutil tx info       Get information about a transaction
        ktmutil tx force      Force a transaction to a given outcome
        ktmutil tx forget     Forget a committed transaction
.

MessageId=0x2716
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2716
Language=English
Lists tm and tx objects

Usage:
        ktmutil tx list               Lists all transactions
        ktmutil tx list [{TmGuid}]    Lists transactions in a tm

		Without the optional {TmGuid} argument, the command lists 
		transactions that are visible in the global namespace.
		With the optional {TmGuid} argument, the command lists only
		transactions that currently exist in that tm

		Eg : ktmutil tx list {some-Tm-guid-here}
.

MessageId=0x2717
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2717
Language=English
TmGuid                                 TmLogPath
-------------------------------------- -----------------------------------------
.

MessageId=0x2718
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2718
Language=English
TxGuid                                 Description
-------------------------------------- -----------------------------------------
.

MessageId=0x2719
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2719
Language=English
The KTMUTIL utility requires that you have administrative privileges.
.

MessageId=0x271A
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_271A
Language=English
%1 is an invalid parameter.
.

MessageId=0x271B
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_271B
Language=English
OldestTransactionTxGuid:  %1!s!
.

MessageId=0x271C
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_271C
Language=English
OldestTransactionAge:     %1!s!
.

MessageId=0x271D
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_271D
Language=English
SuperiorResourceManager:     %1!s!
.

MessageId=0x271E
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_271E
Language=English
SubordinateResourceManager:  %1!s!
.

MessageId=0x271F
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_271F
Language=English
    CrmTransactionManagerId:     %1!s!
.

MessageId=0x2720
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2720
Language=English
    CrmResourceManagerId:        %1!s!
.

MessageId=0x2721
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2721
Language=English
    CrmEnlistmentId:             %1!s!
.

MessageId=0x2722
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2722
Language=English
SuperiorTransactionManager:  %1!s!
.

MessageId=0x2723
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2723
Language=English
SuperiorRmDescription:       %1!s!
.

MessageId=0x2724
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2724
Language=English
SuperiorEnlistment:          %1!s!
.

MessageId=0x2725
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2725
Language=English
SubordinateEnlistment:       %1!s!
.

MessageId=0x2726
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2726
Language=English
Log Path:                 %1!s!
.

MessageId=0x2727
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2727
Language=English
TmGuid:                   %1!s!
.

MessageId=0x2728
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2728
Language=English
TxGuid:                      %1!s!
.

MessageId=0x2729
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_2729
Language=English
Outcome:                     Undetermined
.

MessageId=0x272A
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_272A
Language=English
Outcome:                     Committed
.

MessageId=0x272B
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_272B
Language=English
Outcome:                     Rolled Back
.

MessageId=0x272C
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_272C
Language=English
TransactionDescription:     %1!s!
.

MessageId=0x272D
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_272D
Language=English
Usage : 
        ktmutil tm list       Lists all transaction managers
        ktmutil tm info       Get information about a particular transaction manager
.

MessageId=0x272E
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_272E
Language=English
Usage : 
        ktmutil tm info {TmGuid}

		Eg : ktmutil tm info {some-Tm-guid-here}
.

MessageId=0x272F
Severity=Informational
Facility=Null
SymbolicName=MY_MESSAGE_272F
Language=English
The "ktmutil tx force" command can only be used on transactions with an undetermined outcome.
.
