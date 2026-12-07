N=rand(3..8)
es=(2..N).map{[rand(1..._1),_1]}
es+=3.times.map{[a=rand(1..N-1),rand(a+1..N)]}
es.uniq!

puts [N,M=es.size,Q=10]*' '
puts N.times.map{rand(0..1)}*''
es.map{puts _1*' '}
Q.times{puts rand(1..N)}
