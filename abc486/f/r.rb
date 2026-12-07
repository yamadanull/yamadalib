puts T=5
T.times{
  puts n=2*10**5
  puts m=10**18
  n.times{
    puts [rand(1..10**9),rand(1..10**9)]*' '
  }
}
