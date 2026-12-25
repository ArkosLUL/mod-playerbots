use strict;
use warnings;
no warnings 'portable';

$| = 1;
my $BOOT = CORE::time - uptime();
my ($BUSY_S, $HOURS) = @ARGV;
my ($GAP_S, $DEPTH, $END) = (0.4, 192 * 1024, now() + $HOURS * 3600);
my $P = `pgrep -o worldserver`;
chomp $P;
exit 3 unless $P;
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
open(my $mem, '<:raw', "/proc/$P/mem") or die "mem: $!";

my ($sp, $idle, $last, $beat, @shots) = (undef, now(), 0, now());
while (now() < $END && open(my $f, '<', "/proc/$P/task/$P/syscall")) {
    my @a = split ' ', (<$f> // '');
    close $f;
    my $now = now();
    if (@a >= 9) {
        ($sp, $idle) = (hex($a[7]), $now);
        report(\@shots) if @shots;
        @shots = ();
    } elsif (defined $sp && $now - $idle > $BUSY_S && $now - $last > $GAP_S && @shots < 40) {
        my $from = $sp - $DEPTH;
        my $buf = '';
        sysseek($mem, $from, 0);
        sysread($mem, $buf, $DEPTH + 4096);
        my @at = map { $_ >= $lo && $_ < $hi ? $_ - $base : () } reverse unpack('Q<*', $buf);
        push @shots, [$now, $now - $idle, \@at];
        $last = $now;
    }
    if ($now - $beat > 60) { print "ALIVE\n"; $beat = $now }
    select(undef, undef, undef, 0.05);
}

sub uptime {
    open(my $f, '<', '/proc/uptime') or return 0;
    return (split ' ', <$f>)[0];
}

sub now { return $BOOT + uptime() }

sub report {
    my ($shots) = @_;
    my %want = map { $_ => 1 } map { @{ $_->[2] } } @$shots;
    open(my $g, '>', '/tmp/ws-syms.gdb') or return;
    printf $g "echo \@%x\\n\ninfo symbol 0x%x\n", $_, $_ for sort { $a <=> $b } keys %want;
    close $g;
    my (%sym, $cur);
    for (`nice -n 19 gdb -q -batch -x /tmp/ws-syms.gdb $exe 2>/dev/null`) {
        chomp;
        if (/^\@([0-9a-f]+)$/) { $cur = hex($1); next }
        next unless defined $cur;
        s/ in section \S+$//;
        $sym{$cur} = substr($_, 0, 160) unless /^No symbol/;
        undef $cur;
    }
    my $shown = 0;
    for my $s (@$shots) {
        my ($at, $busy, $frames) = @$s;
        printf "SHOT %.3f busy %.1f s\n", $at, $busy;
        my ($n, $prev) = (0, '');
        for my $v (@$frames) {
            my $name = $sym{$v} // next;
            next if $name eq $prev;
            $prev = $name;
            print "    $name\n";
            last if ++$n >= 60;
        }
        last if ++$shown >= 6;
    }
    print "END\n";
}
