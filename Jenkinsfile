
pipeline {
    agent { label 'k8 agent' }

    environment {
        AWS_REGION = 'eu-north-1'
        ECR_REGISTRY = '250326384748.dkr.ecr.eu-north-1.amazonaws.com'
        ECR_REPOSITORY = 'test-repository'
        IMAGE_URI = '250326384748.dkr.ecr.eu-north-1.amazonaws.com/test-repository'
    }

    stages {

        stage('Build Docker Image') {
            steps {
                sh '''
                    docker build -t "$IMAGE_URI:$BUILD_NUMBER" .
                '''
            }
        }

        stage('Login to AWS ECR') {
            steps {
                sh '''
                    aws ecr get-login-password \
                    --region "$AWS_REGION" | \
                    docker login \
                    --username AWS \
                    --password-stdin "$ECR_REGISTRY"
                '''
            }
        }

        stage('Push Image to ECR') {
            steps {
                sh '''
                    docker push "$IMAGE_URI:$BUILD_NUMBER"
                '''
            }
        }

        stage('Refresh Kubernetes ECR Secret') {
            steps {
                sh '''
                    set +x
                    ECR_PASSWORD=$(aws ecr get-login-password \
                    --region "$AWS_REGION")

                    kubectl create secret docker-registry ecr-secret \
                    --docker-server="$ECR_REGISTRY" \
                    --docker-username=AWS \
                    --docker-password="$ECR_PASSWORD" \
                    --dry-run=client -o yaml | kubectl apply -f -

                    unset ECR_PASSWORD
                '''
            }
        }

        stage('Deploy to Kubernetes') {
            steps {
                sh '''
                    kubectl apply -f deployment.yaml

                    kubectl set image deployment/c-application \
                    c-container="$IMAGE_URI:$BUILD_NUMBER"

                    kubectl rollout status deployment/c-application \
                    --timeout=180s
                '''
            }
        }

        stage('Verify Deployment') {
            steps {
                sh '''
                    kubectl get deployments
                    kubectl get pods -o wide
                    kubectl get services
                '''
            }
        }
    }

    post {
        success {
            echo 'CI/CD Pipeline completed successfully!'
        }

        failure {
            echo 'CI/CD Pipeline failed. Check Console Output.'
        }
    }
}

