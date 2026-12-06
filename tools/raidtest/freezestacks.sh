P=$(pgrep -o worldserver) || exit 3
perl - "$P" <<'PERL'
use strict;
use warnings;
my $P = shift;
my %SC = (0 => 'read', 1 => 'write', 3 => 'close', 7 => 'poll', 16 => 'ioctl', 17 => 'pread64', 18 => 'pwrite64',
          19 => 'readv', 20 => 'writev', 23 => 'select', 35 => 'nanosleep', 43 => 'accept', 44 => 'sendto',
          45 => 'recvfrom', 46 => 'sendmsg', 47 => 'recvmsg', 72 => 'fcntl', 73 => 'flock', 74 => 'fsync',
          75 => 'fdatasync', 202 => 'futex', 230 => 'clock_nanosleep', 232 => 'epoll_wait', 257 => 'openat',
          262 => 'newfstatat', 281 => 'epoll_pwait', 288 => 'accept4', 318 => 'getrandom', 332 => 'statx');
my %FD = map { $_ => 1 } (0, 1, 3, 16, 17, 18, 19, 20, 44, 45, 46, 47, 72, 73, 74, 75);
my $exe = readlink("/proc/$P/exe");
my ($base, $lo, $hi);
open(my $maps, '<', "/proc/$P/maps") or die "maps: $!";
while (<$maps>) {
    next unless /\Q$exe\E$/;
    my ($s, $e, $perm) = /^([0-9a-f]+)-([0-9a-f]+) (\S+)/;
    $base //= hex($s);
    ($lo, $hi) = (hex($s), hex($e)) if $perm =~ /x/;
}
close $maps;
open(my $mem, '<', "/proc/$P/mem") or die "mem: $!";
my (%want, @rows);
opendir(my $dir, "/proc/$P/task") or die;
for my $t (sort { $a <=> $b } grep { /^\d+$/ } readdir $dir) {
    my $td = "/proc/$P/task/$t";
    my ($stat, $wchan, $sys) = ('', '', '');
    if (open(my $f, '<', "$td/stat")) { $stat = <$f> // ''; close $f }
    if (open(my $f, '<', "$td/wchan")) { $wchan = <$f> // ''; close $f }
    if (open(my $f, '<', "$td/syscall")) { $sys = <$f> // ''; close $f }
    chomp $sys;
    $stat =~ s/^.*\) //;
    my @s = split ' ', $stat;
    my $line = sprintf("%s %s wchan=%s cpu=%s", $t, $s[0] // '?', $wchan, ($s[11] // 0) + ($s[12] // 0));
    my @a = split ' ', $sys;
    my @frames;
    if (@a >= 9 && $a[0] =~ /^\d+$/) {
        my $n = $a[0];
        $line .= sprintf(" %s(%s)", $SC{$n} // "sys$n", join(',', @a[1 .. 3]));
        if ($FD{$n}) {
            my $fd = hex($a[1]);
            $line .= " fd$fd=" . (readlink("/proc/$P/fd/$fd") // '?');
        }
        if ($n == 257) {
            my $buf = '';
            sysread($mem, $buf, 512) if sysseek($mem, hex($a[2]), 0);
            $buf =~ s/\0.*//s;
            $line .= " path=$buf";
        }
        my $buf = '';
        sysread($mem, $buf, 65536) if sysseek($mem, hex($a[7]), 0);
        my $last = -1;
        for my $v (unpack('Q<*', $buf)) {
            next unless $v >= $lo && $v < $hi && $v != $last;
            push @frames, $v - $base;
            $want{$v - $base} = 1;
            $last = $v;
            last if @frames >= 48;
        }
    } else {
        $line .= " $sys";
    }
    push @rows, [$line, \@frames];
}
open(my $g, '>', '/tmp/fw-syms.gdb') or die;
printf $g "echo \@%x\\n\ninfo symbol 0x%x\n", $_, $_ for sort { $a <=> $b } keys %want;
close $g;
my (%sym, $cur);
for (`gdb -q -batch -x /tmp/fw-syms.gdb $exe 2>/dev/null`) {
    chomp;
    if (/^\@([0-9a-f]+)$/) { $cur = hex($1); next }
    next unless defined $cur;
    s/ in section \S+$//;
    $sym{$cur} = length($_) > 140 ? substr($_, 0, 140) . '...' : $_;
    undef $cur;
}
for my $r (@rows) {
    print $r->[0], "\n";
    print "    ", ($sym{$_} // sprintf('0x%x', $_)), "\n" for @{ $r->[1] };
}
PERL
