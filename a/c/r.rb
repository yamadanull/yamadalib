puts T=10
T.times{
  puts n=rand(3..10)
  puts n.times.map{rand(-3..3)}*' '
}
