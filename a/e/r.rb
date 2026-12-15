puts [N=5000,M=1000]*' '
N.times{
  puts M.times.map{rand(0..1)}*''
}
