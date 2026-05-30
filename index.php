<?php
include 'db.php';
$select = mysqli_query($conn,"SELECT * FROM iot_sec");
$output=[];
if(mysqli_num_rows($select)>0){
    while($rows=mysqli_fetch_array($select)){
        $output=[
            "id" => $rows['id'],
            "distance" => $rows['distance'],
            "status" => $rows['status'],
            "time" => $rows['time']
        ];
    }
    echo json_encode($output);
}
else{
    echo "No data Found";
}
?>